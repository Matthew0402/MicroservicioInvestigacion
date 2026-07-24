#pragma once
#include <memory>
#include <vector>
#include "../domain/MedicoRepository.hpp"
#include "MedicoRequest.hpp"
#include "MedicoResponse.hpp"

class MedicoService {
public:
    explicit MedicoService(std::shared_ptr<MedicoRepository> repo);

    MedicoResponse              crear(const MedicoRequest& req);
    MedicoResponse              actualizar(int id, const MedicoRequest& req);
    bool                        eliminar(int id);
    MedicoResponse              buscarPorId(int id);
    MedicoResponse              buscarPorDni(const std::string& dni);
    std::vector<MedicoResponse> listarTodos();
    std::vector<MedicoResponse> listarPorEspecialidad(const std::string& especialidad);
    std::vector<MedicoResponse> listarDisponibles();
    MedicoResponse              cambiarEstado(int id, const std::string& nuevoEstado);

private:
    std::shared_ptr<MedicoRepository> repo_;

    static Medico         fromRequest(const MedicoRequest& req);
    static MedicoResponse toResponse(const Medico& m);
};
