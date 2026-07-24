#pragma once
#include <string>
#include <stdexcept>
#include "EstadoMedico.hpp"

struct Medico {
    int          id{0};
    std::string  nombres;
    std::string  apellidos;
    std::string  dni;
    std::string  correo;
    std::string  telefono;
    std::string  especialidad;
    EstadoMedico estado{EstadoMedico::ACTIVO};
    std::string  fechaNacimiento;
    std::string  sexo;

    std::string getNombreCompleto() const {
        return nombres + " " + apellidos;
    }

    bool estaDisponible() const {
        return estado == EstadoMedico::ACTIVO;
    }

    void validate() const {
        if (nombres.empty())      throw std::invalid_argument("nombres es requerido");
        if (apellidos.empty())    throw std::invalid_argument("apellidos es requerido");
        if (dni.empty())          throw std::invalid_argument("dni es requerido");
        if (especialidad.empty()) throw std::invalid_argument("especialidad es requerida");
        if (correo.empty())       throw std::invalid_argument("correo es requerido");
    }
};
