#pragma once
#include <string>
#include <stdexcept>
#include "EstadoCita.hpp"

struct Cita {
    int         id{0};
    std::string idExterno;      // UUID — usado para idempotencia
    int         idPaciente{0};
    int         idMedico{0};
    std::string fechaHora;      // ISO 8601: "2026-05-10T14:30:00"
    std::string motivo;
    EstadoCita  estado{EstadoCita::AGENDADA};

    void validate() const {
        if (idExterno.empty())  throw std::invalid_argument("idExterno es requerido");
        if (idPaciente <= 0)    throw std::invalid_argument("idPaciente inválido");
        if (idMedico   <= 0)    throw std::invalid_argument("idMedico inválido");
        if (fechaHora.empty())  throw std::invalid_argument("fechaHora es requerida");
    }

    bool esModificable() const {
        return estado == EstadoCita::AGENDADA || estado == EstadoCita::CONFIRMADA;
    }
};
