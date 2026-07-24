#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// TelemetryService.hpp — versión SECUENCIAL (baseline)
// Sin directivas OpenMP. Todo el procesamiento matemático usa STL estándar.
// La recolección en memoria sí usa std::mutex (thread-safe para el pool HTTP).
// ─────────────────────────────────────────────────────────────────────────────
#include <string>
#include <vector>
#include <atomic>
#include <mutex>
#include <chrono>
#include <cstdint>
#include <thread>

// ── Registro de una petición individual (fila de results_runXX.csv) ──────────
struct RequestRecord {
    int64_t     timeStamp;      // epoch ms al inicio de la petición
    int64_t     elapsed;        // ms de duración total
    std::string label;          // "POST /fichas", "GET /fichas", etc.
    int         responseCode;   // 200, 201, 404, 500…
    bool        success;        // true si responseCode < 400
    int64_t     sentBytes;      // bytes del request
    int64_t     bytes;          // bytes de la respuesta
    std::string threadName;     // "TG_FichaFamiliar 1-N"
    std::string threadGroup;    // siempre "TG_FichaFamiliar"
    int64_t     latency;        // ms hasta primer byte
    int64_t     connectTime;    // ms de handshake TCP
};

// ── Muestra de hardware (fila de cpu/ram_runXX.csv) ──────────────────────────
struct HardwareSample {
    std::string timestamp;
    double   cpuTotalPercent;
    double   cpuUserPercent;
    double   cpuSystemPercent;
    double   cpuIdlePercent;
    double   cpuCoresUsed;
    uint64_t ramTotalMb;
    uint64_t ramUsedMb;
    uint64_t ramFreeMb;
    uint64_t ramAvailableMb;
    double   ramUsedPercent;
    uint64_t swapUsedMb;
    double   swapUsedPercent;
};

// ─────────────────────────────────────────────────────────────────────────────
// TelemetryService — secuencial
// ─────────────────────────────────────────────────────────────────────────────
class TelemetryService {
public:
    explicit TelemetryService(int         runId,
                              std::string outputBase,
                              std::string scenario,
                              std::string mode,
                              int         threads,
                              int         totalReqs);
    ~TelemetryService();

    // API pública
    void recordRequest(RequestRecord rec);          // thread-safe
    void startHardwareMonitor(int intervalMs = 1000);
    void finalize();
    void markStart();
    void markEnd();
    const std::string& outputDir() const { return outputDir_; }

private:
    // Configuración
    int         runId_;
    std::string outputBase_, scenario_, mode_;
    int         threads_, totalReqs_;
    std::string outputDir_, runTag_;

    // Estado
    std::chrono::system_clock::time_point startTime_, endTime_;
    bool started_ = false, finalized_ = false;

    // Almacenamiento thread-safe
    std::vector<RequestRecord>  records_;
    mutable std::mutex          recordsMutex_;
    std::vector<HardwareSample> hwSamples_;
    mutable std::mutex          hwMutex_;

    // Monitor de hardware
    std::thread       monitorThread_;
    std::atomic<bool> monitorRunning_{false};
    int               monitorIntervalMs_{1000};

    // Escritura de artefactos (todos secuenciales, sin OpenMP)
    void writeResultsCsv()   const;
    void writeAggregateCsv() const;
    void writeCpuCsv()       const;
    void writeRamCsv()       const;
    void writeRunMetaJson()  const;

    // Estadísticas (bucles STL estándar, sin OpenMP)
    struct AggregateStats {
        std::string label;
        int64_t samples;
        double  average, median, pct90, pct95, pct99;
        int64_t minVal, maxVal;
        double  stdDev, errorPct, throughput, receivedKBps, sentKBps;
    };
    static AggregateStats computeAggregate(
        const std::string& label,
        const std::vector<RequestRecord>& recs);

    // Hardware
    void monitorLoop(int intervalMs);
    static HardwareSample sampleHardware();

    // Utilidades
    static std::string formatTimestamp(
        const std::chrono::system_clock::time_point& tp);
    static std::string isoNow();
    static std::string zeroPad(int n, int width = 2);
    static std::string sha256Hex(const std::string& path);
    static int64_t     nowEpochMs();
};
