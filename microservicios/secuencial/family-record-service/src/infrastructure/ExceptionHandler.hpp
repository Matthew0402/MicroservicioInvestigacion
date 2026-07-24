#pragma once
#include <functional>
#include <stdexcept>
#include "httplib.h"
#include "json.hpp"
#include "HttpHelpers.hpp"
#include "domain/NotFoundException.hpp"

// ─── Manejo centralizado de excepciones para los handlers HTTP ───────────────
//
// CORRECCION (Tarea Experimental 1, Grupo 1): antes, cualquier
// std::runtime_error (incluyendo fallos reales de infraestructura como
// PostgREST caido o una violacion de restriccion UNIQUE) se mapeaba a
// HTTP 404 "no encontrado". Se reproduijo en vivo que esto ocultaba fallos
// genuinos de backend como si el recurso simplemente no existiera. Ahora:
//   - NotFoundException (el UNICO caso semanticamente "no encontrado")   -> 404
//   - Errores de parseo/tipo de nlohmann::json (entrada del cliente)     -> 400
//   - std::runtime_error genérico (fallo de infraestructura/dependencia) -> 502
//   - Cualquier otra excepcion inesperada                                -> 500
inline void withExceptionHandling(httplib::Response& res,
                                   std::function<void()> handler) {
    try {
        handler();
    } catch (const std::invalid_argument& e) {
        jsonError(res, 400, e.what());
    } catch (const NotFoundException& e) {
        jsonError(res, 404, e.what());
    } catch (const nlohmann::json::exception& e) {
        jsonError(res, 400, e.what());
    } catch (const std::runtime_error& e) {
        jsonError(res, 502, e.what());
    } catch (const std::exception& e) {
        jsonError(res, 500, e.what());
    } catch (...) {
        jsonError(res, 500, "Error interno del servidor");
    }
}
