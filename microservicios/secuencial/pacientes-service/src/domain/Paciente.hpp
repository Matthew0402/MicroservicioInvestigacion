#pragma once
#include <string>
#include <stdexcept>
#include "EstadoPaciente.hpp"

struct Paciente {
    int            id{0};
    std::string    nombres;
    std::string    apellidos;
    std::string    dni;
    std::string    correo;
    std::string    telefono;
    EstadoPaciente estado{EstadoPaciente::ACTIVO};
    std::string    fechaNacimiento;
    std::string    sexo;

    std::string getNombreCompleto() const {
        return nombres + " " + apellidos;
    }

    bool esActivo() const {
        return estado == EstadoPaciente::ACTIVO;
    }

    void validate() const {
        if (nombres.empty())   throw std::invalid_argument("nombres es requerido");
        if (apellidos.empty()) throw std::invalid_argument("apellidos es requerido");
        if (dni.empty())       throw std::invalid_argument("dni es requerido");
    }
};
