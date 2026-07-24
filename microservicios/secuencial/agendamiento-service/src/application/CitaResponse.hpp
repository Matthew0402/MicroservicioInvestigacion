#pragma once
#include <string>

// DTO de salida estándar de la API
struct CitaResponse {
    int         id{0};
    std::string idExterno;
    int         idPaciente{0};
    int         idMedico{0};
    std::string fechaHora;
    std::string motivo;
    std::string estado;
};
