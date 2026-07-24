#include "infrastructure/FichaFamiliarRepositoryImpl.hpp"
#include "infrastructure/FichaFamiliarMapper.hpp"

FichaFamiliarRepositoryImpl::FichaFamiliarRepositoryImpl(
    std::shared_ptr<PostgRestClient> client)
    : client_(std::move(client)) {}

// ─── Buscar por UUID ──────────────────────────────────────────────────────────
std::optional<FichaFamiliar> FichaFamiliarRepositoryImpl::buscarPorId(
    const std::string& id) {
    // PostgREST filtra UUID con eq. igual que cualquier otro tipo
    auto j = client_->getOne("ficha_familiar", "id=eq." + id);
    if (j.is_null()) return std::nullopt;
    return FichaFamiliarMapper::fromJson(j);
}

// ─── Buscar por número de ficha ───────────────────────────────────────────────
std::optional<FichaFamiliar> FichaFamiliarRepositoryImpl::buscarPorNumero(
    const std::string& numeroFicha) {
    auto j = client_->getOne("ficha_familiar", "numero_ficha=eq." + numeroFicha);
    if (j.is_null()) return std::nullopt;
    return FichaFamiliarMapper::fromJson(j);
}

// ─── Listar todas ─────────────────────────────────────────────────────────────
std::vector<FichaFamiliar> FichaFamiliarRepositoryImpl::listarTodas() {
    auto arr = client_->getAll("ficha_familiar");
    std::vector<FichaFamiliar> result;
    result.reserve(arr.size());
    for (auto& j : arr) result.push_back(FichaFamiliarMapper::fromJson(j));
    return result;
}

// ─── Insertar ─────────────────────────────────────────────────────────────────
FichaFamiliar FichaFamiliarRepositoryImpl::guardar(const FichaFamiliar& ficha) {
    auto j = client_->insert("ficha_familiar", FichaFamiliarMapper::toJson(ficha));
    if (j.is_null())
        throw std::runtime_error("Error al persistir la ficha familiar");
    return FichaFamiliarMapper::fromJson(j);
}

// ─── Actualizar ───────────────────────────────────────────────────────────────
bool FichaFamiliarRepositoryImpl::actualizar(const FichaFamiliar& ficha) {
    return client_->update(
        "ficha_familiar",
        "id=eq." + ficha.id,
        FichaFamiliarMapper::toJson(ficha));
}

// ─── Eliminar ─────────────────────────────────────────────────────────────────
bool FichaFamiliarRepositoryImpl::eliminar(const std::string& id) {
    return client_->remove("ficha_familiar", "id=eq." + id);
}
