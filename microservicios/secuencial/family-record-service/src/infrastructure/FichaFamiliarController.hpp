#pragma once
#include <memory>
#include <atomic>
#include <chrono>
#include "httplib.h"
#include "HttpHelpers.hpp"
#include "application/FichaFamiliarService.hpp"
#include "infrastructure/FichaFamiliarMapper.hpp"
#include "infrastructure/ExceptionHandler.hpp"
#include "infrastructure/TelemetryService.hpp"

// ─────────────────────────────────────────────────────────────────────────────
// FichaFamiliarController — versión secuencial con telemetría inyectada
// El TelemetryService* es opcional: si es nullptr no hay overhead alguno.
// ─────────────────────────────────────────────────────────────────────────────
namespace FichaFamiliarController {

static std::atomic<int> threadCounter_{0};

inline std::string makeThreadName() {
    return "TG_FichaFamiliar 1-" + std::to_string(++threadCounter_);
}

// Wrapper de instrumentación: mide elapsed y registra en TelemetryService.
// Sin OpenMP — ejecución 100% secuencial dentro del handler.
inline void withTelemetry(
    httplib::Response&   res,
    const std::string&   label,
    TelemetryService*    telemetry,
    std::function<void()> handler)
{
    auto t0 = std::chrono::steady_clock::now();
    int64_t epochMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    handler();   // pipeline secuencial: validar → guardar → publicar

    int64_t elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - t0).count();

    if (telemetry) {
        RequestRecord rec;
        rec.timeStamp   = epochMs;
        rec.elapsed     = elapsedMs;
        rec.label       = label;
        rec.responseCode= res.status;
        rec.success     = (res.status >= 200 && res.status < 400);
        rec.sentBytes   = static_cast<int64_t>(res.body.size());
        rec.bytes       = static_cast<int64_t>(res.body.size());
        rec.threadName  = makeThreadName();
        rec.threadGroup = "TG_FichaFamiliar";
        rec.latency     = elapsedMs;
        rec.connectTime = 0;
        telemetry->recordRequest(std::move(rec));  // thread-safe (mutex interno)
    }
}

inline void setup(httplib::Server& svr,
                  std::shared_ptr<FichaFamiliarService> service,
                  TelemetryService* telemetry = nullptr)
{
    // ── POST /fichas ──────────────────────────────────────────────────────────
    svr.Post("/fichas", [service, telemetry](
        const httplib::Request& req, httplib::Response& res)
    {
        withTelemetry(res, "POST /fichas", telemetry, [&]() {
            withExceptionHandling(res, [&]() {
                auto j = parseBody(req);
                FichaFamiliarRequest fr;
                fr.numeroFicha   = j.value("numero_ficha",   "");
                fr.nombreFamilia = j.value("nombre_familia", "");
                fr.jefeHogar     = j.value("jefe_hogar",     "");
                fr.direccion     = j.value("direccion",      "");
                jsonCreated(res, FichaFamiliarMapper::responseToJson(service->crear(fr)));
            });
        });
    });

    // ── GET /fichas ───────────────────────────────────────────────────────────
    svr.Get("/fichas", [service, telemetry](
        const httplib::Request& req, httplib::Response& res)
    {
        withTelemetry(res, "GET /fichas", telemetry, [&]() {
            withExceptionHandling(res, [&]() {
                if (req.has_param("numero_ficha")) {
                    auto f = service->buscarPorNumero(req.get_param_value("numero_ficha"));
                    jsonOk(res, FichaFamiliarMapper::responseToJson(f));
                    return;
                }
                auto fichas = service->listarTodas();
                nlohmann::json arr = nlohmann::json::array();
                for (auto& f : fichas) arr.push_back(FichaFamiliarMapper::responseToJson(f));
                jsonOk(res, arr);
            });
        });
    });

    // ── GET /fichas/:id ───────────────────────────────────────────────────────
    svr.Get(R"(/fichas/([0-9a-fA-F\-]+))", [service, telemetry](
        const httplib::Request& req, httplib::Response& res)
    {
        withTelemetry(res, "GET /fichas/:id", telemetry, [&]() {
            withExceptionHandling(res, [&]() {
                jsonOk(res, FichaFamiliarMapper::responseToJson(
                    service->buscarPorId(req.matches[1])));
            });
        });
    });

    // ── PATCH /fichas/:id ─────────────────────────────────────────────────────
    svr.Patch(R"(/fichas/([0-9a-fA-F\-]+))", [service, telemetry](
        const httplib::Request& req, httplib::Response& res)
    {
        withTelemetry(res, "PATCH /fichas/:id", telemetry, [&]() {
            withExceptionHandling(res, [&]() {
                auto j = parseBody(req);
                FichaFamiliarRequest fr;
                fr.nombreFamilia = j.value("nombre_familia", "");
                fr.jefeHogar     = j.value("jefe_hogar",     "");
                fr.direccion     = j.value("direccion",      "");
                jsonOk(res, FichaFamiliarMapper::responseToJson(
                    service->actualizar(req.matches[1], fr)));
            });
        });
    });

    // ── DELETE /fichas/:id ────────────────────────────────────────────────────
    svr.Delete(R"(/fichas/([0-9a-fA-F\-]+))", [service, telemetry](
        const httplib::Request& req, httplib::Response& res)
    {
        withTelemetry(res, "DELETE /fichas/:id", telemetry, [&]() {
            withExceptionHandling(res, [&]() {
                // CORRECCION (Tarea Experimental 1, Grupo 1): antes se
                // descartaba el bool de service->eliminar(), por lo que la
                // API respondia 200 incluso cuando el borrado real fallaba
                // (reproducido en vivo revocando el permiso DELETE en la
                // BD). Ahora el resultado se propaga correctamente.
                bool eliminado = service->eliminar(req.matches[1]);
                if (eliminado) {
                    jsonOk(res, {{"mensaje", "Ficha familiar eliminada"}});
                } else {
                    jsonError(res, 502,
                              "No se pudo eliminar la ficha familiar: el repositorio no confirmo el borrado");
                }
            });
        });
    });

    // ── GET /health ───────────────────────────────────────────────────────────
    svr.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        jsonOk(res, {{"status", "ok"}, {"service", "family-record-service"}});
    });

    // ── GET /telemetry/status ─────────────────────────────────────────────────
    svr.Get("/telemetry/status", [telemetry](
        const httplib::Request&, httplib::Response& res)
    {
        if (!telemetry) { jsonOk(res, {{"telemetry","disabled"}}); return; }
        jsonOk(res, {{"telemetry","enabled"},{"output_dir", telemetry->outputDir()}});
    });
}

} // namespace FichaFamiliarController
