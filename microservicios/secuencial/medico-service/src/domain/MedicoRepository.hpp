#pragma once
#include <vector>
#include <optional>
#include <string>
#include "Medico.hpp"

class MedicoRepository {
public:
    virtual ~MedicoRepository() = default;

    virtual std::optional<Medico> buscarPorId(int id)                          = 0;
    virtual std::optional<Medico> buscarPorDni(const std::string& dni)         = 0;
    virtual std::vector<Medico>   listarTodos()                                = 0;
    virtual std::vector<Medico>   listarPorEspecialidad(const std::string& esp)= 0;
    virtual std::vector<Medico>   listarDisponibles()                          = 0;
    virtual Medico                guardar(const Medico& m)                     = 0;
    virtual bool                  actualizar(const Medico& m)                  = 0;
    virtual bool                  eliminar(int id)                             = 0;
};
