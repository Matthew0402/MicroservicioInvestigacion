#pragma once
#include <string>

// ─── DTO de entrada (HTTP → Application) ─────────────────────────────────────
struct FichaFamiliarRequest {
    std::string numeroFicha;
    std::string nombreFamilia;
    std::string jefeHogar;
    std::string direccion;
};
