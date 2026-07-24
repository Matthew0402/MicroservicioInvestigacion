#pragma once
#include <vector>
#include <optional>
#include <string>
#include "FichaFamiliar.hpp"

// ─── Puerto de salida (repositorio) ──────────────────────────────────────────
class FichaFamiliarRepository {
public:
    virtual ~FichaFamiliarRepository() = default;

    virtual std::optional<FichaFamiliar> buscarPorId(const std::string& id)                  = 0;
    virtual std::optional<FichaFamiliar> buscarPorNumero(const std::string& numeroFicha)     = 0;
    virtual std::vector<FichaFamiliar>   listarTodas()                                       = 0;
    virtual FichaFamiliar                guardar(const FichaFamiliar& ficha)                 = 0;
    virtual bool                         actualizar(const FichaFamiliar& ficha)              = 0;
    virtual bool                         eliminar(const std::string& id)                     = 0;
};
