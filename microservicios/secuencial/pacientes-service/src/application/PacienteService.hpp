#pragma once
#include <memory>
#include <vector>
#include "../domain/PacienteRepository.hpp"
#include "PacienteRequest.hpp"
#include "PacienteResponse.hpp"

class PacienteService {
public:
    explicit PacienteService(std::shared_ptr<PacienteRepository> repo);

    PacienteResponse              crear(const PacienteRequest& req);
    PacienteResponse              actualizar(int id, const PacienteRequest& req);
    bool                          eliminar(int id);
    PacienteResponse              buscarPorId(int id);
    PacienteResponse              buscarPorDni(const std::string& dni);
    std::vector<PacienteResponse> listarTodos();
    PacienteResponse              cambiarEstado(int id, const std::string& nuevoEstado);

private:
    std::shared_ptr<PacienteRepository> repo_;

    static Paciente         fromRequest(const PacienteRequest& req);
    static PacienteResponse toResponse(const Paciente& p);
};
