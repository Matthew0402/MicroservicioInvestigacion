#pragma once
namespace RabbitConfig {
    constexpr const char* EXCHANGE    = "citas.exchange";
    constexpr const char* QUEUE       = "medicos.queue";
    constexpr const char* BINDING_KEY = "citas.cita-agendada";  // solo citas agendadas
}
