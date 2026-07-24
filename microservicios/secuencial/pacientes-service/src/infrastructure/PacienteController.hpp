#pragma once
#include <memory>
#include "httplib.h"
#include "HttpHelpers.hpp"
#include "application/PacienteService.hpp"
#include "infrastructure/PacienteMapper.hpp"
#include "infrastructure/ExceptionHandler.hpp"

namespace PacienteController {

inline void setup(httplib::Server& svr, std::shared_ptr<PacienteService> service) {

    // POST /pacientes
    svr.Post("/pacientes", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            auto j = parseBody(req);
            PacienteRequest pr;
            pr.nombres          = j.value("nombres",          "");
            pr.apellidos        = j.value("apellidos",        "");
            pr.dni              = j.value("dni",              "");
            pr.correo           = j.value("correo",           "");
            pr.telefono         = j.value("telefono",         "");
            pr.fechaNacimiento  = j.value("fecha_nacimiento", "");
            pr.sexo             = j.value("sexo",             "");
            jsonCreated(res, PacienteMapper::responseToJson(service->crear(pr)));
        });
    });

    // GET /pacientes
    svr.Get("/pacientes", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            // Búsqueda por DNI si viene como query param: GET /pacientes?dni=12345678
            if (req.has_param("dni")) {
                auto p = service->buscarPorDni(req.get_param_value("dni"));
                jsonOk(res, PacienteMapper::responseToJson(p));
                return;
            }
            auto pacientes = service->listarTodos();
            nlohmann::json arr = nlohmann::json::array();
            for (auto& p : pacientes) arr.push_back(PacienteMapper::responseToJson(p));
            jsonOk(res, arr);
        });
    });

    // GET /pacientes/:id
    svr.Get(R"(/pacientes/(\d+))", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            int id = std::stoi(req.matches[1]);
            jsonOk(res, PacienteMapper::responseToJson(service->buscarPorId(id)));
        });
    });

    // PATCH /pacientes/:id
    svr.Patch(R"(/pacientes/(\d+))", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            int id = std::stoi(req.matches[1]);
            auto j = parseBody(req);
            PacienteRequest pr;
            pr.nombres         = j.value("nombres",          "");
            pr.apellidos       = j.value("apellidos",        "");
            pr.correo          = j.value("correo",           "");
            pr.telefono        = j.value("telefono",         "");
            pr.fechaNacimiento = j.value("fecha_nacimiento", "");
            pr.sexo            = j.value("sexo",             "");
            jsonOk(res, PacienteMapper::responseToJson(service->actualizar(id, pr)));
        });
    });

    // PATCH /pacientes/:id/estado
    svr.Patch(R"(/pacientes/(\d+)/estado)", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            int id = std::stoi(req.matches[1]);
            auto j = parseBody(req);
            std::string estado = j.value("estado", "");
            if (estado.empty()) throw std::invalid_argument("estado es requerido");
            jsonOk(res, PacienteMapper::responseToJson(service->cambiarEstado(id, estado)));
        });
    });

    // DELETE /pacientes/:id
    svr.Delete(R"(/pacientes/(\d+))", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            int id = std::stoi(req.matches[1]);
            service->eliminar(id);
            jsonOk(res, {{"mensaje", "Paciente eliminado"}});
        });
    });
}

} // namespace PacienteController
