// ─────────────────────────────────────────────────────────────────────────────
// main.cpp — family-record-service SECUENCIAL con telemetría Q1
// Sin OpenMP. Procesamiento secuencial puro para benchmark baseline.
// ─────────────────────────────────────────────────────────────────────────────
#include <iostream>
#include <iomanip>
#include <memory>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <csignal>
#include <atomic>

#include "httplib.h"
#include "PostgRestClient.hpp"
#include "AmqpConnection.hpp"
#include "application/FichaFamiliarService.hpp"
#include "infrastructure/FichaFamiliarRepositoryImpl.hpp"
#include "infrastructure/RabbitFichaPublisher.hpp"
#include "infrastructure/FichaFamiliarController.hpp"
#include "infrastructure/TelemetryService.hpp"

// ── Señales para shutdown limpio (invoca finalize → exporta artefactos) ───────
static std::atomic<bool>  g_shutdown{false};
static TelemetryService*  g_telemetry = nullptr;
static httplib::Server*   g_server    = nullptr;

static void signalHandler(int sig) {
    std::cout << "\n[family-record] Senal " << sig << " — shutdown limpio...\n";
    g_shutdown.store(true);
    if (g_server)    g_server->stop();
    if (g_telemetry) g_telemetry->finalize();
}

static const char* env(const char* key, const char* def) {
    const char* v = std::getenv(key);
    return (v && v[0] != '\0') ? v : def;
}

int main() {
    // ── Configuración ─────────────────────────────────────────────────────────
    const std::string pgHost     = env("POSTGREST_HOST",           "localhost");
    const int         pgPort     = std::atoi(env("POSTGREST_PORT", "3000"));
    const std::string rabbitHost = env("RABBIT_HOST",              "localhost");
    const int         rabbitPort = std::atoi(env("RABBIT_PORT",    "5672"));
    const std::string rabbitUser = env("RABBIT_USER",              "guest");
    const std::string rabbitPass = env("RABBIT_PASS",              "guest");
    const int         port       = std::atoi(env("PORT",           "8084"));

    // Telemetría
    const int         runId      = std::atoi(env("TELEMETRY_RUN_ID",         "1"));
    const std::string outputBase = env("TELEMETRY_OUTPUT_DIR",  "/data/telemetry");
    const std::string scenario   = env("TELEMETRY_SCENARIO",    "family_record_secuencial");
    const std::string mode       = env("TELEMETRY_MODE",        "secuencial");
    const int         threads    = std::atoi(env("TELEMETRY_THREADS",        "200"));
    const int         totalReqs  = std::atoi(env("TELEMETRY_TOTAL_REQS",     "10000"));
    const int         hwInterval = std::atoi(env("TELEMETRY_HW_INTERVAL_MS", "1000"));

    std::cout << "[family-record] family-record-service SECUENCIAL v1.0\n"
              << "  PostgREST : " << pgHost << ":" << pgPort << "\n"
              << "  RabbitMQ  : " << rabbitHost << ":" << rabbitPort << "\n"
              << "  Puerto    : " << port << "\n";

    // ── PostgREST ─────────────────────────────────────────────────────────────
    auto pgClient = std::make_shared<PostgRestClient>(pgHost, pgPort);

    // ── RabbitMQ con reintentos ───────────────────────────────────────────────
    std::shared_ptr<AmqpConnection> amqp;
    for (int i = 5; i > 0; --i) {
        try {
            amqp = std::make_shared<AmqpConnection>(rabbitHost, rabbitPort,
                                                    rabbitUser, rabbitPass);
            std::cout << "[family-record] Conectado a RabbitMQ\n";
            break;
        } catch (const std::exception& e) {
            std::cerr << "[family-record] RabbitMQ no disponible ("
                      << i << " intentos): " << e.what() << "\n";
            std::this_thread::sleep_for(std::chrono::seconds(3));
        }
    }
    if (!amqp) {
        std::cerr << "[family-record] No se pudo conectar a RabbitMQ.\n";
        return 1;
    }

    // ── Inyección de dependencias ─────────────────────────────────────────────
    auto repo      = std::make_shared<FichaFamiliarRepositoryImpl>(pgClient);
    auto publisher = std::make_shared<RabbitFichaPublisher>(amqp);
    auto service   = std::make_shared<FichaFamiliarService>(repo, publisher);

    // ── TelemetryService (secuencial, sin OpenMP) ─────────────────────────────
    auto telemetry = std::make_unique<TelemetryService>(
        runId, outputBase, scenario, mode, threads, totalReqs);
    g_telemetry = telemetry.get();
    telemetry->markStart();
    telemetry->startHardwareMonitor(hwInterval);

    // ── Señales de sistema ────────────────────────────────────────────────────
    std::signal(SIGINT,  signalHandler);
    std::signal(SIGTERM, signalHandler);

    // ── Servidor HTTP ─────────────────────────────────────────────────────────
    // Pool fijo de 40 hilos — igual al número de hilos JMeter.
    // Esto aísla el efecto del CPU del efecto de contención del pool,
    // haciendo que la variable independiente sea solo el número de cores.
    // El valor se puede sobreescribir con HTTP_POOL_SIZE si se necesita.
    const int poolSize = std::atoi(env("HTTP_POOL_SIZE", "40"));
    httplib::Server svr;
    g_server = &svr;
    svr.new_task_queue = [poolSize] {
        return new httplib::ThreadPool(poolSize);
    };
    std::cout << "[family-record] HTTP pool : " << poolSize << " hilos\n";

    FichaFamiliarController::setup(svr, service, telemetry.get());

    std::cout << "[family-record] Escuchando en :" << port << "\n";
    svr.listen("0.0.0.0", port);

    // ── Shutdown limpio ───────────────────────────────────────────────────────
    telemetry->markEnd();
    if (!g_shutdown.load()) telemetry->finalize();

    std::cout << "[family-record] Servicio detenido.\n";
    return 0;
}
