#include "infrastructure/CitaRepositoryImpl.hpp"
#include "infrastructure/CitaMapper.hpp"

CitaRepositoryImpl::CitaRepositoryImpl(std::shared_ptr<PostgRestClient> client)
    : client_(std::move(client)) {}

std::optional<Cita> CitaRepositoryImpl::buscarPorIdExterno(const std::string& idExterno) {
    auto j = client_->getOne("citas", "id_externo=eq." + idExterno);
    if (j.is_null()) return std::nullopt;
    return CitaMapper::fromJson(j);
}

std::optional<Cita> CitaRepositoryImpl::buscarPorId(int id) {
    auto j = client_->getOne("citas", "id_cita=eq." + std::to_string(id));
    if (j.is_null()) return std::nullopt;
    return CitaMapper::fromJson(j);
}

std::vector<Cita> CitaRepositoryImpl::listarTodas() {
    auto arr = client_->getAll("citas");
    std::vector<Cita> result;
    for (auto& j : arr) result.push_back(CitaMapper::fromJson(j));
    return result;
}

Cita CitaRepositoryImpl::guardar(const Cita& cita) {
    auto j = client_->insert("citas", CitaMapper::toJson(cita));
    if (j.is_null()) throw std::runtime_error("Error al persistir la cita");
    return CitaMapper::fromJson(j);
}

bool CitaRepositoryImpl::actualizar(const Cita& cita) {
    nlohmann::json j = CitaMapper::toJson(cita);
    return client_->update("citas", "id_cita=eq." + std::to_string(cita.id), j);
}
