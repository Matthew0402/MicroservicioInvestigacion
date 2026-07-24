#pragma once
#include <string>

enum class EstadoMedico {
    ACTIVO,
    INACTIVO,
    VACACIONES,
    SUSPENDIDO
};

inline std::string estadoMedicoToString(EstadoMedico e) {
    switch (e) {
        case EstadoMedico::ACTIVO:     return "ACTIVO";
        case EstadoMedico::INACTIVO:   return "INACTIVO";
        case EstadoMedico::VACACIONES: return "VACACIONES";
        case EstadoMedico::SUSPENDIDO: return "SUSPENDIDO";
    }
    return "ACTIVO";
}

inline EstadoMedico estadoMedicoFromString(const std::string& s) {
    if (s == "INACTIVO")   return EstadoMedico::INACTIVO;
    if (s == "VACACIONES") return EstadoMedico::VACACIONES;
    if (s == "SUSPENDIDO") return EstadoMedico::SUSPENDIDO;
    return EstadoMedico::ACTIVO;
}
