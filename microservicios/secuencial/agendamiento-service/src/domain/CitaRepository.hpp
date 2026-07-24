#pragma once
#include <vector>
#include <optional>
#include <string>
#include "Cita.hpp"

// Puerto de salida (implementado por CitaRepositoryImpl en infrastructure/)
class CitaRepository {
public:
    virtual ~CitaRepository() = default;

    virtual std::optional<Cita> buscarPorIdExterno(const std::string& idExterno) = 0;
    virtual std::optional<Cita> buscarPorId(int id)                              = 0;
    virtual std::vector<Cita>   listarTodas()                                    = 0;
    virtual Cita                guardar(const Cita& cita)                        = 0;
    virtual bool                actualizar(const Cita& cita)                     = 0;
};
