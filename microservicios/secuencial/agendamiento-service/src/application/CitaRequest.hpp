#pragma once
#include <string>

// DTO de entrada: agendar / modificar
struct CitaRequest {
    std::string idExterno;      // UUID provisto por el cliente (idempotencia)
    int         idPaciente{0};
    int         idMedico{0};
    std::string fechaHora;      // "2026-05-10T14:30:00"
    std::string motivo;
};
