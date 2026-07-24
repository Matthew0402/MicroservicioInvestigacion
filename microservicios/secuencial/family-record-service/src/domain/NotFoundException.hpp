#pragma once
#include <stdexcept>
#include <string>

// Excepcion especifica para "recurso no encontrado", distinta de
// std::runtime_error generico (que ahora representa fallos de
// infraestructura: base de datos, red, PostgREST caido, etc.).
//
// Antes de esta correccion (Tarea Experimental 1, Grupo 1), ambos casos
// eran indistinguibles -- FichaFamiliarService lanzaba std::runtime_error
// tanto para "no encontrado" como (indirectamente, via
// FichaFamiliarRepositoryImpl::guardar) para fallos reales de
// infraestructura, y ExceptionHandler.hpp mapeaba TODOS los
// std::runtime_error a HTTP 404. Ver
// software_quality/architecture_quality_review.csv y
// software_quality/api_response_quality_review.csv para la evidencia
// reproducida en vivo de este defecto.
class NotFoundException : public std::runtime_error {
public:
    explicit NotFoundException(const std::string& message) : std::runtime_error(message) {}
};
