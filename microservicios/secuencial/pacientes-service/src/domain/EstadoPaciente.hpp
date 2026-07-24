#pragma once
#include <string>

enum class EstadoPaciente {
    ACTIVO,
    INACTIVO,
    SUSPENDIDO
};

inline std::string estadoPacienteToString(EstadoPaciente e) {
    switch (e) {
        case EstadoPaciente::ACTIVO:     return "ACTIVO";
        case EstadoPaciente::INACTIVO:   return "INACTIVO";
        case EstadoPaciente::SUSPENDIDO: return "SUSPENDIDO";
    }
    return "ACTIVO";
}

inline EstadoPaciente estadoPacienteFromString(const std::string& s) {
    if (s == "INACTIVO")   return EstadoPaciente::INACTIVO;
    if (s == "SUSPENDIDO") return EstadoPaciente::SUSPENDIDO;
    return EstadoPaciente::ACTIVO;
}
