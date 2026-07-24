#pragma once
#include <memory>
#include <vector>
#include "../domain/CitaRepository.hpp"
#include "../domain/CitaEventPublisher.hpp"
#include "CitaRequest.hpp"
#include "CitaResponse.hpp"

class CitaService {
public:
    CitaService(std::shared_ptr<CitaRepository>    repo,
                std::shared_ptr<CitaEventPublisher> publisher);

    CitaResponse              agendar(const CitaRequest& req);
    CitaResponse              modificar(int id, const CitaRequest& req);
    CitaResponse              anular(int id);
    CitaResponse              buscarPorId(int id);
    std::vector<CitaResponse> listarTodas();

private:
    std::shared_ptr<CitaRepository>    repo_;
    std::shared_ptr<CitaEventPublisher> publisher_;

    // Conversiones internas (sin depender de CitaMapper de infrastructure)
    static Cita        fromRequest(const CitaRequest& req);
    static CitaResponse toResponse(const Cita& cita);
};
