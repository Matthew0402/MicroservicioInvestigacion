#pragma once
#include <vector>
#include <optional>
#include <string>
#include "Paciente.hpp"

class PacienteRepository {
public:
    virtual ~PacienteRepository() = default;

    virtual std::optional<Paciente> buscarPorId(int id)                    = 0;
    virtual std::optional<Paciente> buscarPorDni(const std::string& dni)   = 0;
    virtual std::vector<Paciente>   listarTodos()                          = 0;
    virtual Paciente                guardar(const Paciente& p)             = 0;
    virtual bool                    actualizar(const Paciente& p)          = 0;
    virtual bool                    eliminar(int id)                       = 0;
};
