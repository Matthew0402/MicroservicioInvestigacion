#pragma once
#include <string>

// ─── Configuración de RabbitMQ para family-record-service ────────────────────
namespace RabbitConfig {
    // Cola directa (sin exchange topic): publicación directa a la cola
    constexpr const char* QUEUE = "fichas.queue";
}
