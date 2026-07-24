#include "PacienteService.hpp"
#include <stdexcept>

PacienteService::PacienteService(std::shared_ptr<PacienteRepository> repo)
    : repo_(std::move(repo)) {}

PacienteResponse PacienteService::crear(const PacienteRequest& req) {
    Paciente p = fromRequest(req);
    p.validate();
    return toResponse(repo_->guardar(p));
}

PacienteResponse PacienteService::actualizar(int id, const PacienteRequest& req) {
    auto existing = repo_->buscarPorId(id);
    if (!existing.has_value())
        throw std::runtime_error("Paciente no encontrado: " + std::to_string(id));

    Paciente p = existing.value();
    if (!req.nombres.empty())          p.nombres          = req.nombres;
    if (!req.apellidos.empty())        p.apellidos        = req.apellidos;
    if (!req.correo.empty())           p.correo           = req.correo;
    if (!req.telefono.empty())         p.telefono         = req.telefono;
    if (!req.fechaNacimiento.empty())  p.fechaNacimiento  = req.fechaNacimiento;
    if (!req.sexo.empty())             p.sexo             = req.sexo;

    repo_->actualizar(p);
    return toResponse(p);
}

bool PacienteService::eliminar(int id) {
    auto existing = repo_->buscarPorId(id);
    if (!existing.has_value())
        throw std::runtime_error("Paciente no encontrado: " + std::to_string(id));
    return repo_->eliminar(id);
}

PacienteResponse PacienteService::buscarPorId(int id) {
    auto p = repo_->buscarPorId(id);
    if (!p.has_value())
        throw std::runtime_error("Paciente no encontrado: " + std::to_string(id));
    return toResponse(p.value());
}

PacienteResponse PacienteService::buscarPorDni(const std::string& dni) {
    auto p = repo_->buscarPorDni(dni);
    if (!p.has_value())
        throw std::runtime_error("Paciente no encontrado con DNI: " + dni);
    return toResponse(p.value());
}

std::vector<PacienteResponse> PacienteService::listarTodos() {
    auto pacientes = repo_->listarTodos();
    std::vector<PacienteResponse> result;
    result.reserve(pacientes.size());
    for (auto& p : pacientes) result.push_back(toResponse(p));
    return result;
}

PacienteResponse PacienteService::cambiarEstado(int id, const std::string& nuevoEstado) {
    auto existing = repo_->buscarPorId(id);
    if (!existing.has_value())
        throw std::runtime_error("Paciente no encontrado: " + std::to_string(id));

    Paciente p = existing.value();
    p.estado = estadoPacienteFromString(nuevoEstado);
    repo_->actualizar(p);
    return toResponse(p);
}

Paciente PacienteService::fromRequest(const PacienteRequest& req) {
    Paciente p;
    p.nombres          = req.nombres;
    p.apellidos        = req.apellidos;
    p.dni              = req.dni;
    p.correo           = req.correo;
    p.telefono         = req.telefono;
    p.fechaNacimiento  = req.fechaNacimiento;
    p.sexo             = req.sexo;
    return p;
}

PacienteResponse PacienteService::toResponse(const Paciente& p) {
    return {p.id, p.nombres, p.apellidos, p.getNombreCompleto(),
            p.dni, p.correo, p.telefono,
            estadoPacienteToString(p.estado), p.fechaNacimiento, p.sexo};
}
