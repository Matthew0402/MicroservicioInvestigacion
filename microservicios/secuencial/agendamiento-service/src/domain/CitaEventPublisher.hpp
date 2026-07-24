#pragma once
#include <string>
#include "Cita.hpp"

// Puerto de salida (implementado por RabbitCitaPublisher en infrastructure/)
class CitaEventPublisher {
public:
    virtual ~CitaEventPublisher() = default;

    // evento: "cita-agendada" | "cita-modificada" | "cita-anulada"
    virtual void publicar(const Cita& cita, const std::string& evento) = 0;
};
