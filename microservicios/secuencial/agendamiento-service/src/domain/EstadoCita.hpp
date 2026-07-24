#pragma once
#include <string>

enum class EstadoCita {
    AGENDADA,
    CONFIRMADA,
    MODIFICADA,
    ANULADA
};

inline std::string estadoCitaToString(EstadoCita e) {
    switch (e) {
        case EstadoCita::AGENDADA:   return "AGENDADA";
        case EstadoCita::CONFIRMADA: return "CONFIRMADA";
        case EstadoCita::MODIFICADA: return "MODIFICADA";
        case EstadoCita::ANULADA:    return "ANULADA";
    }
    return "AGENDADA";
}

inline EstadoCita estadoCitaFromString(const std::string& s) {
    if (s == "CONFIRMADA") return EstadoCita::CONFIRMADA;
    if (s == "MODIFICADA") return EstadoCita::MODIFICADA;
    if (s == "ANULADA")    return EstadoCita::ANULADA;
    return EstadoCita::AGENDADA;
}
