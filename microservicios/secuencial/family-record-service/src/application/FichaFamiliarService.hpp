#pragma once
#include <memory>
#include <vector>
#include "../domain/FichaFamiliarRepository.hpp"
#include "../domain/FichaEventPublisher.hpp"
#include "FichaFamiliarRequest.hpp"
#include "FichaFamiliarResponse.hpp"

class FichaFamiliarService {
public:
    FichaFamiliarService(std::shared_ptr<FichaFamiliarRepository> repo,
                         std::shared_ptr<FichaEventPublisher>     publisher);

    FichaFamiliarResponse              crear(const FichaFamiliarRequest& req);
    FichaFamiliarResponse              actualizar(const std::string& id, const FichaFamiliarRequest& req);
    bool                               eliminar(const std::string& id);
    FichaFamiliarResponse              buscarPorId(const std::string& id);
    FichaFamiliarResponse              buscarPorNumero(const std::string& numeroFicha);
    std::vector<FichaFamiliarResponse> listarTodas();

private:
    std::shared_ptr<FichaFamiliarRepository> repo_;
    std::shared_ptr<FichaEventPublisher>     publisher_;

    static FichaFamiliar         fromRequest(const FichaFamiliarRequest& req);
    static FichaFamiliarResponse toResponse(const FichaFamiliar& f);
};
