#include "MedicoService.hpp"
#include <stdexcept>

MedicoService::MedicoService(std::shared_ptr<MedicoRepository> repo)
    : repo_(std::move(repo)) {}

MedicoResponse MedicoService::crear(const MedicoRequest& req) {
    Medico m = fromRequest(req);
    m.validate();
    return toResponse(repo_->guardar(m));
}

MedicoResponse MedicoService::actualizar(int id, const MedicoRequest& req) {
    auto existing = repo_->buscarPorId(id);
    if (!existing.has_value())
        throw std::runtime_error("Médico no encontrado: " + std::to_string(id));

    Medico m = existing.value();
    if (!req.nombres.empty())         m.nombres         = req.nombres;
    if (!req.apellidos.empty())       m.apellidos       = req.apellidos;
    if (!req.correo.empty())          m.correo          = req.correo;
    if (!req.telefono.empty())        m.telefono        = req.telefono;
    if (!req.especialidad.empty())    m.especialidad    = req.especialidad;
    if (!req.fechaNacimiento.empty()) m.fechaNacimiento = req.fechaNacimiento;
    if (!req.sexo.empty())            m.sexo            = req.sexo;

    repo_->actualizar(m);
    return toResponse(m);
}

bool MedicoService::eliminar(int id) {
    auto existing = repo_->buscarPorId(id);
    if (!existing.has_value())
        throw std::runtime_error("Médico no encontrado: " + std::to_string(id));
    return repo_->eliminar(id);
}

MedicoResponse MedicoService::buscarPorId(int id) {
    auto m = repo_->buscarPorId(id);
    if (!m.has_value())
        throw std::runtime_error("Médico no encontrado: " + std::to_string(id));
    return toResponse(m.value());
}

MedicoResponse MedicoService::buscarPorDni(const std::string& dni) {
    auto m = repo_->buscarPorDni(dni);
    if (!m.has_value())
        throw std::runtime_error("Médico no encontrado con DNI: " + dni);
    return toResponse(m.value());
}

std::vector<MedicoResponse> MedicoService::listarTodos() {
    auto medicos = repo_->listarTodos();
    std::vector<MedicoResponse> result;
    result.reserve(medicos.size());
    for (auto& m : medicos) result.push_back(toResponse(m));
    return result;
}

std::vector<MedicoResponse> MedicoService::listarPorEspecialidad(const std::string& esp) {
    auto medicos = repo_->listarPorEspecialidad(esp);
    std::vector<MedicoResponse> result;
    for (auto& m : medicos) result.push_back(toResponse(m));
    return result;
}

std::vector<MedicoResponse> MedicoService::listarDisponibles() {
    auto medicos = repo_->listarDisponibles();
    std::vector<MedicoResponse> result;
    for (auto& m : medicos) result.push_back(toResponse(m));
    return result;
}

MedicoResponse MedicoService::cambiarEstado(int id, const std::string& nuevoEstado) {
    auto existing = repo_->buscarPorId(id);
    if (!existing.has_value())
        throw std::runtime_error("Médico no encontrado: " + std::to_string(id));

    Medico m = existing.value();
    m.estado = estadoMedicoFromString(nuevoEstado);
    repo_->actualizar(m);
    return toResponse(m);
}

Medico MedicoService::fromRequest(const MedicoRequest& req) {
    Medico m;
    m.nombres         = req.nombres;
    m.apellidos       = req.apellidos;
    m.dni             = req.dni;
    m.correo          = req.correo;
    m.telefono        = req.telefono;
    m.especialidad    = req.especialidad;
    m.fechaNacimiento = req.fechaNacimiento;
    m.sexo            = req.sexo;
    return m;
}

MedicoResponse MedicoService::toResponse(const Medico& m) {
    return {m.id, m.nombres, m.apellidos, m.getNombreCompleto(),
            m.dni, m.correo, m.telefono, m.especialidad,
            estadoMedicoToString(m.estado), m.estaDisponible(),
            m.fechaNacimiento, m.sexo};
}
