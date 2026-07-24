#include "CitaService.hpp"
#include <stdexcept>

CitaService::CitaService(std::shared_ptr<CitaRepository>    repo,
                         std::shared_ptr<CitaEventPublisher> publisher)
    : repo_(std::move(repo)), publisher_(std::move(publisher)) {}

// ─── Agendar ─────────────────────────────────────────────────────────────────
CitaResponse CitaService::agendar(const CitaRequest& req) {
    // Idempotencia: misma solicitud con el mismo idExterno → retorna la cita existente
    auto existing = repo_->buscarPorIdExterno(req.idExterno);
    if (existing.has_value())
        return toResponse(existing.value());

    Cita cita = fromRequest(req);
    cita.validate();

    Cita saved = repo_->guardar(cita);
    publisher_->publicar(saved, "cita-agendada");
    return toResponse(saved);
}

// ─── Modificar ───────────────────────────────────────────────────────────────
CitaResponse CitaService::modificar(int id, const CitaRequest& req) {
    auto existing = repo_->buscarPorId(id);
    if (!existing.has_value())
        throw std::runtime_error("Cita no encontrada: " + std::to_string(id));

    Cita cita = existing.value();
    if (!cita.esModificable())
        throw std::invalid_argument(
            "La cita no puede modificarse en estado: " + estadoCitaToString(cita.estado));

    if (req.idMedico   > 0)        cita.idMedico  = req.idMedico;
    if (!req.fechaHora.empty())    cita.fechaHora = req.fechaHora;
    if (!req.motivo.empty())       cita.motivo    = req.motivo;
    cita.estado = EstadoCita::MODIFICADA;

    repo_->actualizar(cita);
    publisher_->publicar(cita, "cita-modificada");
    return toResponse(cita);
}

// ─── Anular ──────────────────────────────────────────────────────────────────
CitaResponse CitaService::anular(int id) {
    auto existing = repo_->buscarPorId(id);
    if (!existing.has_value())
        throw std::runtime_error("Cita no encontrada: " + std::to_string(id));

    Cita cita = existing.value();
    cita.estado = EstadoCita::ANULADA;
    repo_->actualizar(cita);
    publisher_->publicar(cita, "cita-anulada");
    return toResponse(cita);
}

// ─── Consultas ───────────────────────────────────────────────────────────────
CitaResponse CitaService::buscarPorId(int id) {
    auto cita = repo_->buscarPorId(id);
    if (!cita.has_value())
        throw std::runtime_error("Cita no encontrada: " + std::to_string(id));
    return toResponse(cita.value());
}

std::vector<CitaResponse> CitaService::listarTodas() {
    auto citas = repo_->listarTodas();
    std::vector<CitaResponse> result;
    result.reserve(citas.size());
    for (auto& c : citas) result.push_back(toResponse(c));
    return result;
}

// ─── Conversiones privadas ───────────────────────────────────────────────────
Cita CitaService::fromRequest(const CitaRequest& req) {
    Cita c;
    c.idExterno  = req.idExterno;
    c.idPaciente = req.idPaciente;
    c.idMedico   = req.idMedico;
    c.fechaHora  = req.fechaHora;
    c.motivo     = req.motivo;
    return c;
}

CitaResponse CitaService::toResponse(const Cita& c) {
    return {c.id, c.idExterno, c.idPaciente, c.idMedico,
            c.fechaHora, c.motivo, estadoCitaToString(c.estado)};
}
