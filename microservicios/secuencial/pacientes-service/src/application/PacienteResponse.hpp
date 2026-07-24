#pragma once
#include <string>

struct PacienteResponse {
    int         id{0};
    std::string nombres;
    std::string apellidos;
    std::string nombreCompleto;
    std::string dni;
    std::string correo;
    std::string telefono;
    std::string estado;
    std::string fechaNacimiento;
    std::string sexo;
};
