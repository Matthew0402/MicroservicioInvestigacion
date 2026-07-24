#pragma once
#include <string>
#include <stdexcept>

// ─── Entidad de dominio ───────────────────────────────────────────────────────
// Refleja la tabla ficha_familiar (PK = UUID como string).
struct FichaFamiliar {
    std::string id;              // UUID generado por PostgreSQL
    std::string numeroFicha;     // UNIQUE NOT NULL
    std::string nombreFamilia;   // NOT NULL
    std::string jefeHogar;       // NOT NULL
    std::string direccion;       // NOT NULL
    std::string fechaCreacion;   // TIMESTAMP WITH TIME ZONE (ISO-8601)

    void validate() const {
        if (numeroFicha.empty())   throw std::invalid_argument("numero_ficha es requerido");
        if (nombreFamilia.empty()) throw std::invalid_argument("nombre_familia es requerido");
        if (jefeHogar.empty())     throw std::invalid_argument("jefe_hogar es requerido");
        if (direccion.empty())     throw std::invalid_argument("direccion es requerida");
    }
};
