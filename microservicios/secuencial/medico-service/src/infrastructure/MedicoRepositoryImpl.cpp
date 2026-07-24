#include "infrastructure/MedicoRepositoryImpl.hpp"
#include "infrastructure/MedicoMapper.hpp"

MedicoRepositoryImpl::MedicoRepositoryImpl(std::shared_ptr<PostgRestClient> client)
    : client_(std::move(client)) {}

std::optional<Medico> MedicoRepositoryImpl::buscarPorId(int id) {
    auto j = client_->getOne("medicos", "id_medico=eq." + std::to_string(id));
    if (j.is_null()) return std::nullopt;
    return MedicoMapper::fromJson(j);
}

std::optional<Medico> MedicoRepositoryImpl::buscarPorDni(const std::string& dni) {
    auto j = client_->getOne("medicos", "dni=eq." + dni);
    if (j.is_null()) return std::nullopt;
    return MedicoMapper::fromJson(j);
}

std::vector<Medico> MedicoRepositoryImpl::listarTodos() {
    auto arr = client_->getAll("medicos");
    std::vector<Medico> result;
    for (auto& j : arr) result.push_back(MedicoMapper::fromJson(j));
    return result;
}

std::vector<Medico> MedicoRepositoryImpl::listarPorEspecialidad(const std::string& esp) {
    auto arr = client_->getAll("medicos", "especialidad=eq." + esp + "&estado=eq.ACTIVO");
    std::vector<Medico> result;
    for (auto& j : arr) result.push_back(MedicoMapper::fromJson(j));
    return result;
}

std::vector<Medico> MedicoRepositoryImpl::listarDisponibles() {
    auto arr = client_->getAll("medicos", "estado=eq.ACTIVO");
    std::vector<Medico> result;
    for (auto& j : arr) result.push_back(MedicoMapper::fromJson(j));
    return result;
}

Medico MedicoRepositoryImpl::guardar(const Medico& m) {
    auto j = client_->insert("medicos", MedicoMapper::toJson(m));
    if (j.is_null()) throw std::runtime_error("Error al persistir el médico");
    return MedicoMapper::fromJson(j);
}

bool MedicoRepositoryImpl::actualizar(const Medico& m) {
    return client_->update("medicos",
                           "id_medico=eq." + std::to_string(m.id),
                           MedicoMapper::toJson(m));
}

bool MedicoRepositoryImpl::eliminar(int id) {
    return client_->remove("medicos", "id_medico=eq." + std::to_string(id));
}
