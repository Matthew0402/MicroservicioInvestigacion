#pragma once
namespace RabbitConfig {
    constexpr const char* EXCHANGE    = "citas.exchange";
    constexpr const char* QUEUE       = "pacientes.queue";
    constexpr const char* BINDING_KEY = "citas.*";   // escucha todos los eventos de citas
}
