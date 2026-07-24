#pragma once
#include <memory>
#include "domain/PacienteRepository.hpp"
#include "PostgRestClient.hpp"

class PacienteRepositoryImpl : public PacienteRepository {
public:
    explicit PacienteRepositoryImpl(std::shared_ptr<PostgRestClient> client);

    std::optional<Paciente> buscarPorId(int id)                  override;
    std::optional<Paciente> buscarPorDni(const std::string& dni) override;
    std::vector<Paciente>   listarTodos()                        override;
    Paciente                guardar(const Paciente& p)           override;
    bool                    actualizar(const Paciente& p)        override;
    bool                    eliminar(int id)                     override;

private:
    std::shared_ptr<PostgRestClient> client_;
};
