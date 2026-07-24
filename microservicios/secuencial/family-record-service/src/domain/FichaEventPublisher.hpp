#pragma once
#include <string>
#include "FichaFamiliar.hpp"

// ─── Puerto de salida (mensajería) ───────────────────────────────────────────
// Implementado por RabbitFichaPublisher en infrastructure/
class FichaEventPublisher {
public:
    virtual ~FichaEventPublisher() = default;

    // evento: "ficha-creada" | "ficha-actualizada" | "ficha-eliminada"
    virtual void publicar(const FichaFamiliar& ficha, const std::string& evento) = 0;
};
