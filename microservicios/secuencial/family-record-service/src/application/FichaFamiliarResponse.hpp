#pragma once
#include <string>

// ─── DTO de salida (Application → HTTP) ──────────────────────────────────────
struct FichaFamiliarResponse {
    std::string id;
    std::string numeroFicha;
    std::string nombreFamilia;
    std::string jefeHogar;
    std::string direccion;
    std::string fechaCreacion;
};
