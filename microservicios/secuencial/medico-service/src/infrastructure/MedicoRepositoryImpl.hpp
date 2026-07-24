#pragma once
#include <memory>
#include "domain/MedicoRepository.hpp"
#include "PostgRestClient.hpp"

class MedicoRepositoryImpl : public MedicoRepository {
public:
    explicit MedicoRepositoryImpl(std::shared_ptr<PostgRestClient> client);

    std::optional<Medico> buscarPorId(int id)                           override;
    std::optional<Medico> buscarPorDni(const std::string& dni)          override;
    std::vector<Medico>   listarTodos()                                 override;
    std::vector<Medico>   listarPorEspecialidad(const std::string& esp) override;
    std::vector<Medico>   listarDisponibles()                           override;
    Medico                guardar(const Medico& m)                      override;
    bool                  actualizar(const Medico& m)                   override;
    bool                  eliminar(int id)                              override;

private:
    std::shared_ptr<PostgRestClient> client_;
};
