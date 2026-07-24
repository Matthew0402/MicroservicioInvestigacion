#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <cstdlib>
#include "httplib.h"
#include "PostgRestClient.hpp"
#include "AmqpConnection.hpp"
#include "application/CitaService.hpp"
#include "infrastructure/CitaRepositoryImpl.hpp"
#include "infrastructure/RabbitCitaPublisher.hpp"
#include "infrastructure/CitaController.hpp"

static const char* env(const char* key, const char* def) {
    const char* v = std::getenv(key);
    return v ? v : def;
}

int main() {
    const std::string pgHost    = env("POSTGREST_HOST", "localhost");
    const int         pgPort    = std::atoi(env("POSTGREST_PORT", "3001"));
    const std::string rabbitHost = env("RABBIT_HOST", "localhost");
    const int         rabbitPort = std::atoi(env("RABBIT_PORT", "5672"));
    const std::string rabbitUser = env("RABBIT_USER", "guest");
    const std::string rabbitPass = env("RABBIT_PASS", "guest");
    const int         port       = std::atoi(env("PORT", "8081"));

    // ── PostgREST client ─────────────────────────────────────────────────────
    auto pgClient = std::make_shared<PostgRestClient>(pgHost, pgPort);

    // ── RabbitMQ connection (con reintentos) ─────────────────────────────────
    std::shared_ptr<AmqpConnection> amqp;
    for (int i = 5; i > 0; --i) {
        try {
            amqp = std::make_shared<AmqpConnection>(rabbitHost, rabbitPort, rabbitUser, rabbitPass);
            std::cout << "[agendamiento] Conectado a RabbitMQ\n";
            break;
        } catch (const std::exception& e) {
            std::cerr << "[agendamiento] RabbitMQ no disponible (" << i << " intentos): "
                      << e.what() << "\n";
            std::this_thread::sleep_for(std::chrono::seconds(3));
        }
    }
    if (!amqp) {
        std::cerr << "[agendamiento] No se pudo conectar a RabbitMQ. Saliendo.\n";
        return 1;
    }

    // ── Inyección de dependencias ────────────────────────────────────────────
    auto repo      = std::make_shared<CitaRepositoryImpl>(pgClient);
    auto publisher = std::make_shared<RabbitCitaPublisher>(amqp);
    auto service   = std::make_shared<CitaService>(repo, publisher);

    // ── Servidor HTTP ────────────────────────────────────────────────────────
    httplib::Server svr;
    CitaController::setup(svr, service);

    std::cout << "[agendamiento] Escuchando en :" << port << "\n";
    svr.listen("0.0.0.0", port);

    return 0;
}
