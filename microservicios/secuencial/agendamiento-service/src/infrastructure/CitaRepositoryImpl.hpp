#pragma once
#include <memory>
#include "domain/CitaRepository.hpp"
#include "PostgRestClient.hpp"

class CitaRepositoryImpl : public CitaRepository {
public:
    explicit CitaRepositoryImpl(std::shared_ptr<PostgRestClient> client);

    std::optional<Cita> buscarPorIdExterno(const std::string& idExterno) override;
    std::optional<Cita> buscarPorId(int id)                              override;
    std::vector<Cita>   listarTodas()                                    override;
    Cita                guardar(const Cita& cita)                        override;
    bool                actualizar(const Cita& cita)                     override;

private:
    std::shared_ptr<PostgRestClient> client_;
};
