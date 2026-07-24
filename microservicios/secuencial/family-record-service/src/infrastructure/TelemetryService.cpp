// ─────────────────────────────────────────────────────────────────────────────
// TelemetryService.cpp — versión SECUENCIAL (baseline)
// Sin #pragma omp. Procesamiento con bucles STL estándar.
// Mutex protege la recolección concurrente del pool de hilos HTTP.
// Salida CSV idéntica a la versión paralela para comparación científica.
// ─────────────────────────────────────────────────────────────────────────────
#include "TelemetryService.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <ctime>
#include <filesystem>

#if defined(__linux__)
#  include <sys/sysinfo.h>
#  include <fstream>
#elif defined(_WIN32)
#  include <windows.h>
#  include <psapi.h>
#  pragma comment(lib, "psapi.lib")
#endif

namespace fs = std::filesystem;

// ─── Constructor / Destructor ─────────────────────────────────────────────────
TelemetryService::TelemetryService(int runId, std::string outputBase,
    std::string scenario, std::string mode, int threads, int totalReqs)
    : runId_(runId), outputBase_(std::move(outputBase))
    , scenario_(std::move(scenario)), mode_(std::move(mode))
    , threads_(threads), totalReqs_(totalReqs)
{
    runTag_    = "run" + zeroPad(runId_);
    outputDir_ = outputBase_ + "/" + runTag_;
    fs::create_directories(outputDir_);
}

TelemetryService::~TelemetryService() {
    if (!finalized_) { try { finalize(); } catch (...) {} }
}

// ─── API pública ──────────────────────────────────────────────────────────────
void TelemetryService::markStart() {
    startTime_ = std::chrono::system_clock::now();
    started_   = true;
}

void TelemetryService::markEnd() {
    endTime_ = std::chrono::system_clock::now();
}

// Thread-safe: el pool de hilos HTTP llama esto concurrentemente.
// El lock dura microsegundos (solo push_back).
void TelemetryService::recordRequest(RequestRecord rec) {
    std::lock_guard<std::mutex> lk(recordsMutex_);
    records_.push_back(std::move(rec));
}

void TelemetryService::startHardwareMonitor(int intervalMs) {
    monitorIntervalMs_ = intervalMs;
    monitorRunning_.store(true);
    monitorThread_ = std::thread([this, intervalMs]() { monitorLoop(intervalMs); });
}

void TelemetryService::finalize() {
    if (finalized_) return;
    finalized_ = true;

    // 1. Detener monitor de hardware
    monitorRunning_.store(false);
    if (monitorThread_.joinable()) monitorThread_.join();

    // 2. Marcar fin si no fue explícito
    if (endTime_ == std::chrono::system_clock::time_point{}) markEnd();

    // 3. Exportar artefactos — todo SECUENCIAL, un archivo tras otro.
    //    Sin #pragma omp. Orden determinista garantizado.
    std::cout << "[telemetry] Exportando artefactos en: " << outputDir_ << "\n";
    writeResultsCsv();
    writeAggregateCsv();
    writeCpuCsv();
    writeRamCsv();
    writeRunMetaJson();   // siempre al final: necesita checksums de los 4 anteriores
    std::cout << "[telemetry] Exportacion completada.\n";
}

// ─── results_runXX.csv ────────────────────────────────────────────────────────
void TelemetryService::writeResultsCsv() const {
    std::string path = outputDir_ + "/results_" + runTag_ + ".csv";
    std::ofstream f(path);
    if (!f.is_open()) { std::cerr << "[telemetry] ERROR abriendo " << path << "\n"; return; }

    f << "timeStamp,elapsed,label,responseCode,success,"
         "sentBytes,bytes,threadName,threadGroup,Latency,Connect Time\n";

    std::vector<RequestRecord> snapshot;
    { std::lock_guard<std::mutex> lk(recordsMutex_); snapshot = records_; }

    // Bucle secuencial estándar — sin OpenMP
    for (const auto& r : snapshot) {
        f << r.timeStamp    << ','
          << r.elapsed      << ','
          << r.label        << ','
          << r.responseCode << ','
          << (r.success ? "true" : "false") << ','
          << r.sentBytes    << ','
          << r.bytes        << ','
          << r.threadName   << ','
          << r.threadGroup  << ','
          << r.latency      << ','
          << r.connectTime  << '\n';
    }
    std::cout << "[telemetry] results_" << runTag_ << ".csv -> "
              << snapshot.size() << " registros\n";
}

// ─── aggregate_runXX.csv ──────────────────────────────────────────────────────
void TelemetryService::writeAggregateCsv() const {
    std::string path = outputDir_ + "/aggregate_" + runTag_ + ".csv";
    std::ofstream f(path);
    if (!f.is_open()) { std::cerr << "[telemetry] ERROR abriendo " << path << "\n"; return; }

    f << "Label,# Samples,Average,Median,90% Line,95% Line,99% Line,"
         "Min,Max,Std. Dev.,Error %,Throughput,Received KB/sec,Sent KB/sec\n";

    std::vector<RequestRecord> snapshot;
    { std::lock_guard<std::mutex> lk(recordsMutex_); snapshot = records_; }

    // Recopilar labels únicas — bucle secuencial
    std::vector<std::string> labels;
    for (const auto& r : snapshot)
        if (std::find(labels.begin(), labels.end(), r.label) == labels.end())
            labels.push_back(r.label);

    auto writeRow = [&](const AggregateStats& s) {
        f << std::fixed << std::setprecision(2)
          << s.label << ',' << s.samples << ',' << s.average << ','
          << s.median << ',' << s.pct90 << ',' << s.pct95 << ',' << s.pct99 << ','
          << s.minVal << ',' << s.maxVal << ',' << s.stdDev << ','
          << s.errorPct << ',' << s.throughput << ','
          << s.receivedKBps << ',' << s.sentKBps << '\n';
    };

    for (const auto& lbl : labels) {
        std::vector<RequestRecord> subset;
        for (const auto& r : snapshot)
            if (r.label == lbl) subset.push_back(r);
        writeRow(computeAggregate(lbl, subset));
    }
    writeRow(computeAggregate("TOTAL", snapshot));
    std::cout << "[telemetry] aggregate_" << runTag_ << ".csv -> "
              << labels.size() << " labels + TOTAL\n";
}

// ─── cpu_runXX.csv ────────────────────────────────────────────────────────────
void TelemetryService::writeCpuCsv() const {
    std::string path = outputDir_ + "/cpu_" + runTag_ + ".csv";
    std::ofstream f(path);
    if (!f.is_open()) { std::cerr << "[telemetry] ERROR abriendo " << path << "\n"; return; }

    f << "timestamp,cpu_total_percent,cpu_user_percent,"
         "cpu_system_percent,cpu_idle_percent,cpu_cores_used\n";

    std::vector<HardwareSample> snap;
    { std::lock_guard<std::mutex> lk(hwMutex_); snap = hwSamples_; }

    for (const auto& s : snap) {
        f << std::fixed << std::setprecision(1)
          << s.timestamp       << ',' << s.cpuTotalPercent  << ','
          << s.cpuUserPercent  << ',' << s.cpuSystemPercent << ','
          << s.cpuIdlePercent  << ',' << s.cpuCoresUsed     << '\n';
    }
    std::cout << "[telemetry] cpu_" << runTag_ << ".csv -> "
              << snap.size() << " muestras\n";
}

// ─── ram_runXX.csv ────────────────────────────────────────────────────────────
void TelemetryService::writeRamCsv() const {
    std::string path = outputDir_ + "/ram_" + runTag_ + ".csv";
    std::ofstream f(path);
    if (!f.is_open()) { std::cerr << "[telemetry] ERROR abriendo " << path << "\n"; return; }

    f << "timestamp,ram_total_mb,ram_used_mb,ram_free_mb,ram_available_mb,"
         "ram_used_percent,swap_used_mb,swap_used_percent\n";

    std::vector<HardwareSample> snap;
    { std::lock_guard<std::mutex> lk(hwMutex_); snap = hwSamples_; }

    for (const auto& s : snap) {
        f << std::fixed << std::setprecision(1)
          << s.timestamp << ',' << s.ramTotalMb  << ',' << s.ramUsedMb  << ','
          << s.ramFreeMb << ',' << s.ramAvailableMb << ',' << s.ramUsedPercent << ','
          << s.swapUsedMb << ',' << s.swapUsedPercent << '\n';
    }
    std::cout << "[telemetry] ram_" << runTag_ << ".csv -> "
              << snap.size() << " muestras\n";
}

// ─── run_meta.json ────────────────────────────────────────────────────────────
void TelemetryService::writeRunMetaJson() const {
    std::string path = outputDir_ + "/run_meta.json";
    std::ofstream f(path);
    if (!f.is_open()) { std::cerr << "[telemetry] ERROR abriendo " << path << "\n"; return; }

    auto durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime_ - startTime_).count();

    int64_t totalSamples = 0, errorCount = 0;
    {
        std::lock_guard<std::mutex> lk(recordsMutex_);
        totalSamples = static_cast<int64_t>(records_.size());
        for (const auto& r : records_) if (!r.success) ++errorCount;
    }

    unsigned int nCores = std::thread::hardware_concurrency();
    double throughputAvg = (durationMs > 0)
        ? static_cast<double>(totalSamples) / (durationMs / 1000.0) : 0.0;

    std::string resultsHash   = sha256Hex(outputDir_ + "/results_"   + runTag_ + ".csv");
    std::string aggregateHash = sha256Hex(outputDir_ + "/aggregate_" + runTag_ + ".csv");
    std::string cpuHash       = sha256Hex(outputDir_ + "/cpu_"       + runTag_ + ".csv");
    std::string ramHash       = sha256Hex(outputDir_ + "/ram_"       + runTag_ + ".csv");

    f << std::fixed << std::setprecision(3);
    f << "{\n"
      << "  \"run_id\": \""   << runTag_ << "\",\n"
      << "  \"scenario\": {\n"
      << "    \"name\": \""   << scenario_ << "\",\n"
      << "    \"total_requests\": "     << totalReqs_ << ",\n"
      << "    \"concurrent_threads\": " << threads_   << ",\n"
      << "    \"endpoint\": \"POST /fichas\",\n"
      << "    \"service\": \"family-record-service\"\n"
      << "  },\n"
      << "  \"mode\": {\n"
      << "    \"execution\": \""   << mode_ << "\",\n"
      << "    \"openmp_enabled\": false,\n"    // siempre false en secuencial
      << "    \"openmp_threads\": 1\n"
      << "  },\n"
      << "  \"jmeter\": {\n"
      << "    \"version\": \"internal-cpp-telemetry-1.0\",\n"
      << "    \"simulated\": true,\n"
      << "    \"thread_group\": \"TG_FichaFamiliar\",\n"
      << "    \"ramp_up_seconds\": 0,\n"
      << "    \"loop_count\": 1\n"
      << "  },\n"
      << "  \"sut\": {\n"
      << "    \"service\": \"family-record-service\",\n"
      << "    \"version\": \"1.0.0-secuencial\",\n"
      << "    \"language\": \"C++20\",\n"
      << "    \"http_framework\": \"cpp-httplib\",\n"
      << "    \"persistence\": \"PostgREST + PostgreSQL\",\n"
      << "    \"messaging\": \"RabbitMQ (rabbitmq-c)\",\n"
      << "    \"port\": 8084\n"
      << "  },\n"
      << "  \"hardware\": {\n"
      << "    \"cpu_logical_cores\": " << nCores << ",\n"
      << "    \"platform\": \""
#if defined(__linux__)
      << "Linux"
#elif defined(_WIN32)
      << "Windows"
#else
      << "Unknown"
#endif
      << "\"\n  },\n"
      << "  \"experimental_control\": {\n"
      << "    \"warmup_requests\": 0,\n"
      << "    \"cooldown_seconds\": 0,\n"
      << "    \"isolation\": \"single-process\",\n"
      << "    \"gc_forced\": false\n"
      << "  },\n"
      << "  \"timing\": {\n"
      << "    \"start\": \""  << formatTimestamp(startTime_) << "\",\n"
      << "    \"end\": \""    << formatTimestamp(endTime_)   << "\",\n"
      << "    \"duration_ms\": " << durationMs << ",\n"
      << "    \"throughput_avg_rps\": " << throughputAvg << "\n"
      << "  },\n"
      << "  \"integrity\": {\n"
      << "    \"total_samples\": " << totalSamples << ",\n"
      << "    \"error_count\": "   << errorCount   << ",\n"
      << "    \"error_rate_pct\": "
      << (totalSamples > 0 ? static_cast<double>(errorCount)/totalSamples*100.0 : 0.0)
      << ",\n"
      << "    \"artifacts\": {\n"
      << "      \"results_csv\":   \"" << resultsHash   << "\",\n"
      << "      \"aggregate_csv\": \"" << aggregateHash << "\",\n"
      << "      \"cpu_csv\":       \"" << cpuHash       << "\",\n"
      << "      \"ram_csv\":       \"" << ramHash       << "\"\n"
      << "    }\n  }\n}\n";

    std::cout << "[telemetry] run_meta.json generado.\n";
}

// ─── computeAggregate — bucles STL, sin OpenMP ────────────────────────────────
TelemetryService::AggregateStats TelemetryService::computeAggregate(
    const std::string& label, const std::vector<RequestRecord>& recs)
{
    AggregateStats s{};
    s.label   = label;
    s.samples = static_cast<int64_t>(recs.size());
    if (recs.empty()) return s;

    std::vector<int64_t> elapsed(recs.size());
    int64_t sumElapsed = 0, totalBytes = 0, totalSentBytes = 0, errorCount = 0;

    // Acumulación secuencial — std::accumulate equivalente desenrollado
    for (size_t i = 0; i < recs.size(); ++i) {
        elapsed[i]      = recs[i].elapsed;
        sumElapsed     += recs[i].elapsed;
        totalBytes     += recs[i].bytes;
        totalSentBytes += recs[i].sentBytes;
        if (!recs[i].success) ++errorCount;
    }

    // Ordenar para percentiles — O(n log n), STL estándar
    std::sort(elapsed.begin(), elapsed.end());

    size_t n  = elapsed.size();
    s.average = static_cast<double>(sumElapsed) / n;
    s.minVal  = elapsed.front();
    s.maxVal  = elapsed.back();
    s.median  = (n % 2 == 0)
        ? (elapsed[n/2-1] + elapsed[n/2]) / 2.0
        : static_cast<double>(elapsed[n/2]);

    // Percentiles por interpolación lineal — función lambda secuencial
    auto pct = [&](double p) -> double {
        double idx = p / 100.0 * (n - 1);
        size_t lo  = static_cast<size_t>(idx);
        size_t hi  = lo + 1;
        if (hi >= n) return static_cast<double>(elapsed[lo]);
        return elapsed[lo] * (1.0 - (idx - lo)) + elapsed[hi] * (idx - lo);
    };
    s.pct90 = pct(90.0);
    s.pct95 = pct(95.0);
    s.pct99 = pct(99.0);

    // Desviación estándar — std::accumulate explícito, sin OpenMP
    double variance = 0.0;
    for (int64_t e : elapsed) {
        double d = e - s.average;
        variance += d * d;
    }
    s.stdDev   = std::sqrt(variance / n);
    s.errorPct = static_cast<double>(errorCount) / n * 100.0;

    // Rango temporal para throughput — std::min/max_element STL
    int64_t tMin = recs[0].timeStamp;
    int64_t tMax = recs[0].timeStamp + recs[0].elapsed;
    for (size_t i = 1; i < recs.size(); ++i) {
        if (recs[i].timeStamp < tMin)               tMin = recs[i].timeStamp;
        if (recs[i].timeStamp + recs[i].elapsed > tMax) tMax = recs[i].timeStamp + recs[i].elapsed;
    }
    double durationSec = (tMax - tMin) / 1000.0;
    if (durationSec > 0.0) {
        s.throughput   = n / durationSec;
        s.receivedKBps = (totalBytes     / 1024.0) / durationSec;
        s.sentKBps     = (totalSentBytes / 1024.0) / durationSec;
    }
    return s;
}

// ─── Monitor de hardware ──────────────────────────────────────────────────────
void TelemetryService::monitorLoop(int intervalMs) {
    while (monitorRunning_.load()) {
        HardwareSample sample = sampleHardware();
        { std::lock_guard<std::mutex> lk(hwMutex_); hwSamples_.push_back(sample); }
        std::this_thread::sleep_for(std::chrono::milliseconds(intervalMs));
    }
}

HardwareSample TelemetryService::sampleHardware() {
    HardwareSample s{};
    s.timestamp = isoNow();
    unsigned int nCores = std::thread::hardware_concurrency();
    if (nCores == 0) nCores = 1;

#if defined(__linux__)
    struct CpuTimes { uint64_t user,nice,system,idle,iowait,irq,softirq; };
    auto readCpu = []() -> CpuTimes {
        CpuTimes t{};
        std::ifstream f("/proc/stat");
        std::string line; std::getline(f, line);
        std::istringstream ss(line); std::string tag;
        ss >> tag >> t.user >> t.nice >> t.system >> t.idle >> t.iowait >> t.irq >> t.softirq;
        return t;
    };
    CpuTimes t1 = readCpu();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    CpuTimes t2 = readCpu();
    uint64_t dUser = t2.user-t1.user, dNice = t2.nice-t1.nice;
    uint64_t dSys  = t2.system-t1.system, dIrq = (t2.irq-t1.irq)+(t2.softirq-t1.softirq);
    uint64_t dIdle = (t2.idle-t1.idle)+(t2.iowait-t1.iowait);
    uint64_t dTot  = dUser+dNice+dSys+dIdle+dIrq;
    if (dTot > 0) {
        s.cpuUserPercent   = 100.0*(dUser+dNice)/dTot;
        s.cpuSystemPercent = 100.0*(dSys+dIrq)/dTot;
        s.cpuIdlePercent   = 100.0*dIdle/dTot;
        s.cpuTotalPercent  = 100.0 - s.cpuIdlePercent;
    }
    std::ifstream mf("/proc/meminfo");
    std::string key, unit; uint64_t val;
    uint64_t memTotal=0,memFree=0,memAvail=0,swapTotal=0,swapFree=0;
    while (mf >> key >> val >> unit) {
        if      (key=="MemTotal:")     memTotal  = val;
        else if (key=="MemFree:")      memFree   = val;
        else if (key=="MemAvailable:") memAvail  = val;
        else if (key=="SwapTotal:")    swapTotal = val;
        else if (key=="SwapFree:")     swapFree  = val;
    }
    s.ramTotalMb     = memTotal / 1024;
    s.ramFreeMb      = memFree  / 1024;
    s.ramAvailableMb = memAvail / 1024;
    s.ramUsedMb      = s.ramTotalMb - s.ramAvailableMb;
    s.ramUsedPercent = memTotal>0 ? 100.0*s.ramUsedMb/s.ramTotalMb : 0.0;
    uint64_t swapUsed = swapTotal>swapFree ? swapTotal-swapFree : 0;
    s.swapUsedMb      = swapUsed/1024;
    s.swapUsedPercent = swapTotal>0 ? 100.0*swapUsed/swapTotal : 0.0;

#elif defined(_WIN32)
    FILETIME i1,k1,u1,i2,k2,u2;
    GetSystemTimes(&i1,&k1,&u1);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    GetSystemTimes(&i2,&k2,&u2);
    auto ft2u=[](const FILETIME& f)->uint64_t{
        return (static_cast<uint64_t>(f.dwHighDateTime)<<32)|f.dwLowDateTime;};
    uint64_t idle=ft2u(i2)-ft2u(i1), kernel=ft2u(k2)-ft2u(k1), user=ft2u(u2)-ft2u(u1);
    uint64_t total=kernel+user;
    if(total>0){
        s.cpuIdlePercent=100.0*idle/total; s.cpuTotalPercent=100.0-s.cpuIdlePercent;
        s.cpuUserPercent=100.0*user/total; s.cpuSystemPercent=100.0*(kernel-idle)/total;}
    MEMORYSTATUSEX ms{}; ms.dwLength=sizeof(ms); GlobalMemoryStatusEx(&ms);
    s.ramTotalMb=ms.ullTotalPhys/(1024*1024); s.ramAvailableMb=ms.ullAvailPhys/(1024*1024);
    s.ramFreeMb=s.ramAvailableMb; s.ramUsedMb=s.ramTotalMb-s.ramAvailableMb;
    s.ramUsedPercent=ms.dwMemoryLoad;
    uint64_t st=ms.ullTotalPageFile/(1024*1024), sa=ms.ullAvailPageFile/(1024*1024);
    s.swapUsedMb=st>sa?st-sa:0; s.swapUsedPercent=st>0?100.0*s.swapUsedMb/st:0.0;
#else
    s.cpuTotalPercent=s.cpuUserPercent=s.cpuSystemPercent=0.0; s.cpuIdlePercent=100.0;
    s.ramTotalMb=s.ramUsedMb=s.ramFreeMb=s.ramAvailableMb=0;
    s.ramUsedPercent=s.swapUsedMb=s.swapUsedPercent=0.0;
#endif
    s.cpuCoresUsed = s.cpuTotalPercent / 100.0 * nCores;
    return s;
}

// ─── Utilidades ───────────────────────────────────────────────────────────────
std::string TelemetryService::formatTimestamp(
    const std::chrono::system_clock::time_point& tp)
{
    std::time_t t = std::chrono::system_clock::to_time_t(tp);
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%dT%H:%M:%S");
    return ss.str();
}

std::string TelemetryService::isoNow() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

std::string TelemetryService::zeroPad(int n, int width) {
    std::ostringstream ss;
    ss << std::setw(width) << std::setfill('0') << n;
    return ss.str();
}

int64_t TelemetryService::nowEpochMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}

// FNV-1a 64-bit — checksum reproducible para el bloque integrity
std::string TelemetryService::sha256Hex(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f.is_open()) return "file-not-found";
    uint64_t hash = 14695981039346656037ULL;
    char buf[4096];
    while (f.read(buf, sizeof(buf)) || f.gcount() > 0)
        for (std::streamsize i = 0; i < f.gcount(); ++i) {
            hash ^= static_cast<uint8_t>(buf[i]);
            hash *= 1099511628211ULL;
        }
    std::ostringstream ss;
    ss << std::hex << std::setw(16) << std::setfill('0') << hash;
    return ss.str();
}
