#include "infrastructure/PacienteRepositoryImpl.hpp"
#include "infrastructure/PacienteMapper.hpp"

PacienteRepositoryImpl::PacienteRepositoryImpl(std::shared_ptr<PostgRestClient> client)
    : client_(std::move(client)) {}

std::optional<Paciente> PacienteRepositoryImpl::buscarPorId(int id) {
    auto j = client_->getOne("pacientes", "id_paciente=eq." + std::to_string(id));
    if (j.is_null()) return std::nullopt;
    return PacienteMapper::fromJson(j);
}

std::optional<Paciente> PacienteRepositoryImpl::buscarPorDni(const std::string& dni) {
    auto j = client_->getOne("pacientes", "dni=eq." + dni);
    if (j.is_null()) return std::nullopt;
    return PacienteMapper::fromJson(j);
}

std::vector<Paciente> PacienteRepositoryImpl::listarTodos() {
    auto arr = client_->getAll("pacientes");
    std::vector<Paciente> result;
    for (auto& j : arr) result.push_back(PacienteMapper::fromJson(j));
    return result;
}

Paciente PacienteRepositoryImpl::guardar(const Paciente& p) {
    auto j = client_->insert("pacientes", PacienteMapper::toJson(p));
    if (j.is_null()) throw std::runtime_error("Error al persistir el paciente");
    return PacienteMapper::fromJson(j);
}

bool PacienteRepositoryImpl::actualizar(const Paciente& p) {
    return client_->update("pacientes",
                           "id_paciente=eq." + std::to_string(p.id),
                           PacienteMapper::toJson(p));
}

bool PacienteRepositoryImpl::eliminar(int id) {
    return client_->remove("pacientes", "id_paciente=eq." + std::to_string(id));
}
