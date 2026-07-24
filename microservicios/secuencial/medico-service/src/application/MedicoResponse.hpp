#pragma once
#include <string>

struct MedicoResponse {
    int         id{0};
    std::string nombres;
    std::string apellidos;
    std::string nombreCompleto;
    std::string dni;
    std::string correo;
    std::string telefono;
    std::string especialidad;
    std::string estado;
    bool        disponible{false};
    std::string fechaNacimiento;
    std::string sexo;
};
