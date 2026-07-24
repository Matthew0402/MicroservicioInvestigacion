#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <cstdlib>
#include "httplib.h"
#include "PostgRestClient.hpp"
#include "AmqpConnection.hpp"
#include "application/PacienteService.hpp"
#include "infrastructure/PacienteRepositoryImpl.hpp"
#include "infrastructure/PacienteController.hpp"
#include "infrastructure/CitaEventConsumer.hpp"

static const char* env(const char* key, const char* def) {
    const char* v = std::getenv(key);
    return v ? v : def;
}

int main() {
    const std::string pgHost     = env("POSTGREST_HOST", "localhost");
    const int         pgPort     = std::atoi(env("POSTGREST_PORT", "3002"));
    const std::string rabbitHost = env("RABBIT_HOST", "localhost");
    const int         rabbitPort = std::atoi(env("RABBIT_PORT", "5672"));
    const std::string rabbitUser = env("RABBIT_USER", "guest");
    const std::string rabbitPass = env("RABBIT_PASS", "guest");
    const int         port       = std::atoi(env("PORT", "8082"));

    auto pgClient = std::make_shared<PostgRestClient>(pgHost, pgPort);

    // Conexión para HTTP publisher (si fuera necesario) — no aplica aquí
    // Conexión dedicada para el consumer RabbitMQ
    std::shared_ptr<AmqpConnection> amqpConsumer;
    for (int i = 5; i > 0; --i) {
        try {
            amqpConsumer = std::make_shared<AmqpConnection>(
                rabbitHost, rabbitPort, rabbitUser, rabbitPass);
            std::cout << "[pacientes] Conectado a RabbitMQ\n";
            break;
        } catch (const std::exception& e) {
            std::cerr << "[pacientes] RabbitMQ no disponible (" << i << " intentos): "
                      << e.what() << "\n";
            std::this_thread::sleep_for(std::chrono::seconds(3));
        }
    }
    if (!amqpConsumer) {
        std::cerr << "[pacientes] No se pudo conectar a RabbitMQ. Saliendo.\n";
        return 1;
    }

    auto repo     = std::make_shared<PacienteRepositoryImpl>(pgClient);
    auto service  = std::make_shared<PacienteService>(repo);
    auto consumer = std::make_shared<CitaEventConsumer>(amqpConsumer, service);

    // Thread dedicado para consumir eventos RabbitMQ
    std::thread consumerThread([consumer]() { consumer->start(); });
    consumerThread.detach();

    httplib::Server svr;
    PacienteController::setup(svr, service);

    std::cout << "[pacientes] Escuchando en :" << port << "\n";
    svr.listen("0.0.0.0", port);

    return 0;
}
