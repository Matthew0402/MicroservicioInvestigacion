#include "FichaFamiliarService.hpp"
#include "../domain/NotFoundException.hpp"
#include <stdexcept>

FichaFamiliarService::FichaFamiliarService(
    std::shared_ptr<FichaFamiliarRepository> repo,
    std::shared_ptr<FichaEventPublisher>     publisher)
    : repo_(std::move(repo)), publisher_(std::move(publisher)) {}

// ─── Crear ────────────────────────────────────────────────────────────────────
FichaFamiliarResponse FichaFamiliarService::crear(const FichaFamiliarRequest& req) {
    // Idempotencia: si ya existe una ficha con el mismo número, la retorna
    auto existing = repo_->buscarPorNumero(req.numeroFicha);
    if (existing.has_value())
        return toResponse(existing.value());

    FichaFamiliar ficha = fromRequest(req);
    ficha.validate();

    FichaFamiliar saved = repo_->guardar(ficha);
    publisher_->publicar(saved, "ficha-creada");
    return toResponse(saved);
}

// ─── Actualizar ───────────────────────────────────────────────────────────────
FichaFamiliarResponse FichaFamiliarService::actualizar(const std::string& id,
                                                        const FichaFamiliarRequest& req) {
    auto existing = repo_->buscarPorId(id);
    if (!existing.has_value())
        throw NotFoundException("Ficha familiar no encontrada: " + id);

    FichaFamiliar ficha = existing.value();
    // Actualización parcial: solo sobreescribir campos no vacíos
    if (!req.nombreFamilia.empty()) ficha.nombreFamilia = req.nombreFamilia;
    if (!req.jefeHogar.empty())     ficha.jefeHogar     = req.jefeHogar;
    if (!req.direccion.empty())     ficha.direccion     = req.direccion;
    // numero_ficha no se actualiza para preservar la unicidad histórica

    repo_->actualizar(ficha);
    publisher_->publicar(ficha, "ficha-actualizada");
    return toResponse(ficha);
}

// ─── Eliminar ─────────────────────────────────────────────────────────────────
bool FichaFamiliarService::eliminar(const std::string& id) {
    auto existing = repo_->buscarPorId(id);
    if (!existing.has_value())
        throw NotFoundException("Ficha familiar no encontrada: " + id);

    bool ok = repo_->eliminar(id);
    if (ok) publisher_->publicar(existing.value(), "ficha-eliminada");
    return ok;
}

// ─── Consultas ────────────────────────────────────────────────────────────────
FichaFamiliarResponse FichaFamiliarService::buscarPorId(const std::string& id) {
    auto ficha = repo_->buscarPorId(id);
    if (!ficha.has_value())
        throw NotFoundException("Ficha familiar no encontrada: " + id);
    return toResponse(ficha.value());
}

FichaFamiliarResponse FichaFamiliarService::buscarPorNumero(const std::string& numeroFicha) {
    auto ficha = repo_->buscarPorNumero(numeroFicha);
    if (!ficha.has_value())
        throw NotFoundException("Ficha familiar no encontrada con número: " + numeroFicha);
    return toResponse(ficha.value());
}

std::vector<FichaFamiliarResponse> FichaFamiliarService::listarTodas() {
    auto fichas = repo_->listarTodas();
    std::vector<FichaFamiliarResponse> result;
    result.reserve(fichas.size());
    for (auto& f : fichas) result.push_back(toResponse(f));
    return result;
}

// ─── Conversiones privadas ────────────────────────────────────────────────────
FichaFamiliar FichaFamiliarService::fromRequest(const FichaFamiliarRequest& req) {
    FichaFamiliar f;
    f.numeroFicha   = req.numeroFicha;
    f.nombreFamilia = req.nombreFamilia;
    f.jefeHogar     = req.jefeHogar;
    f.direccion     = req.direccion;
    return f;
}

FichaFamiliarResponse FichaFamiliarService::toResponse(const FichaFamiliar& f) {
    return {f.id, f.numeroFicha, f.nombreFamilia, f.jefeHogar, f.direccion, f.fechaCreacion};
}
