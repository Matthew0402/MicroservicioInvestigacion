#pragma once
#include <memory>
#include "httplib.h"
#include "HttpHelpers.hpp"
#include "application/MedicoService.hpp"
#include "infrastructure/MedicoMapper.hpp"
#include "infrastructure/ExceptionHandler.hpp"

namespace MedicoController {

inline void setup(httplib::Server& svr, std::shared_ptr<MedicoService> service) {

    // POST /medicos
    svr.Post("/medicos", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            auto j = parseBody(req);
            MedicoRequest mr;
            mr.nombres         = j.value("nombres",          "");
            mr.apellidos       = j.value("apellidos",        "");
            mr.dni             = j.value("dni",              "");
            mr.correo          = j.value("correo",           "");
            mr.telefono        = j.value("telefono",         "");
            mr.especialidad    = j.value("especialidad",     "");
            mr.fechaNacimiento = j.value("fecha_nacimiento", "");
            mr.sexo            = j.value("sexo",             "");
            jsonCreated(res, MedicoMapper::responseToJson(service->crear(mr)));
        });
    });

    // GET /medicos — lista todos, o filtra por ?especialidad=X o ?disponibles=true
    svr.Get("/medicos", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            std::vector<MedicoResponse> medicos;

            if (req.has_param("disponibles")) {
                medicos = service->listarDisponibles();
            } else if (req.has_param("especialidad")) {
                medicos = service->listarPorEspecialidad(req.get_param_value("especialidad"));
            } else if (req.has_param("dni")) {
                auto m = service->buscarPorDni(req.get_param_value("dni"));
                jsonOk(res, MedicoMapper::responseToJson(m));
                return;
            } else {
                medicos = service->listarTodos();
            }

            nlohmann::json arr = nlohmann::json::array();
            for (auto& m : medicos) arr.push_back(MedicoMapper::responseToJson(m));
            jsonOk(res, arr);
        });
    });

    // GET /medicos/:id
    svr.Get(R"(/medicos/(\d+))", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            int id = std::stoi(req.matches[1]);
            jsonOk(res, MedicoMapper::responseToJson(service->buscarPorId(id)));
        });
    });

    // PATCH /medicos/:id
    svr.Patch(R"(/medicos/(\d+))", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            int id = std::stoi(req.matches[1]);
            auto j = parseBody(req);
            MedicoRequest mr;
            mr.nombres         = j.value("nombres",          "");
            mr.apellidos       = j.value("apellidos",        "");
            mr.correo          = j.value("correo",           "");
            mr.telefono        = j.value("telefono",         "");
            mr.especialidad    = j.value("especialidad",     "");
            mr.fechaNacimiento = j.value("fecha_nacimiento", "");
            mr.sexo            = j.value("sexo",             "");
            jsonOk(res, MedicoMapper::responseToJson(service->actualizar(id, mr)));
        });
    });

    // PATCH /medicos/:id/estado
    svr.Patch(R"(/medicos/(\d+)/estado)", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            int id = std::stoi(req.matches[1]);
            auto j = parseBody(req);
            std::string estado = j.value("estado", "");
            if (estado.empty()) throw std::invalid_argument("estado es requerido");
            jsonOk(res, MedicoMapper::responseToJson(service->cambiarEstado(id, estado)));
        });
    });

    // DELETE /medicos/:id
    svr.Delete(R"(/medicos/(\d+))", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            int id = std::stoi(req.matches[1]);
            service->eliminar(id);
            jsonOk(res, {{"mensaje", "Médico eliminado"}});
        });
    });
}

} // namespace MedicoController
