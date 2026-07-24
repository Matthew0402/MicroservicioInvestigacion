#pragma once
#include <memory>
#include "httplib.h"
#include "HttpHelpers.hpp"
#include "application/CitaService.hpp"
#include "infrastructure/CitaMapper.hpp"
#include "infrastructure/ExceptionHandler.hpp"

namespace CitaController {

inline void setup(httplib::Server& svr, std::shared_ptr<CitaService> service) {

    // POST /citas — Agendar cita
    svr.Post("/citas", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            auto j = parseBody(req);
            CitaRequest cr;
            cr.idExterno  = j.value("id_externo",  "");
            cr.idPaciente = j.value("id_paciente",  0);
            cr.idMedico   = j.value("id_medico",    0);
            cr.fechaHora  = j.value("fecha_hora",   "");
            cr.motivo     = j.value("motivo",       "");
            jsonCreated(res, CitaMapper::responseToJson(service->agendar(cr)));
        });
    });

    // GET /citas — Listar todas
    svr.Get("/citas", [service](const httplib::Request&, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            auto citas = service->listarTodas();
            nlohmann::json arr = nlohmann::json::array();
            for (auto& c : citas) arr.push_back(CitaMapper::responseToJson(c));
            jsonOk(res, arr);
        });
    });

    // GET /citas/:id — Buscar por id
    svr.Get(R"(/citas/(\d+))", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            int id = std::stoi(req.matches[1]);
            jsonOk(res, CitaMapper::responseToJson(service->buscarPorId(id)));
        });
    });

    // PATCH /citas/:id — Modificar
    svr.Patch(R"(/citas/(\d+))", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            int id = std::stoi(req.matches[1]);
            auto j = parseBody(req);
            CitaRequest cr;
            cr.idMedico  = j.value("id_medico",  0);
            cr.fechaHora = j.value("fecha_hora", "");
            cr.motivo    = j.value("motivo",     "");
            jsonOk(res, CitaMapper::responseToJson(service->modificar(id, cr)));
        });
    });

    // DELETE /citas/:id — Anular
    svr.Delete(R"(/citas/(\d+))", [service](const httplib::Request& req, httplib::Response& res) {
        withExceptionHandling(res, [&]() {
            int id = std::stoi(req.matches[1]);
            jsonOk(res, CitaMapper::responseToJson(service->anular(id)));
        });
    });
}

} // namespace CitaController
