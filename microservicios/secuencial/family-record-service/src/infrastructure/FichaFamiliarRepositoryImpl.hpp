#pragma once
#include <memory>
#include "domain/FichaFamiliarRepository.hpp"
#include "PostgRestClient.hpp"

class FichaFamiliarRepositoryImpl : public FichaFamiliarRepository {
public:
    explicit FichaFamiliarRepositoryImpl(std::shared_ptr<PostgRestClient> client);

    std::optional<FichaFamiliar> buscarPorId(const std::string& id)              override;
    std::optional<FichaFamiliar> buscarPorNumero(const std::string& numeroFicha) override;
    std::vector<FichaFamiliar>   listarTodas()                                   override;
    FichaFamiliar                guardar(const FichaFamiliar& ficha)             override;
    bool                         actualizar(const FichaFamiliar& ficha)          override;
    bool                         eliminar(const std::string& id)                 override;

private:
    std::shared_ptr<PostgRestClient> client_;
};
