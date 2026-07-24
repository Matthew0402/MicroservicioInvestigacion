#pragma once
#include <string>
#include "json.hpp"
#include "domain/Cita.hpp"
#include "application/CitaRequest.hpp"
#include "application/CitaResponse.hpp"

// Conversiones entre Cita (dominio) ↔ JSON (PostgREST) ↔ CitaResponse (API)
namespace CitaMapper {

    inline std::string jsonStr(const nlohmann::json& j, const std::string& key) {
        if (!j.contains(key) || j[key].is_null()) return "";
        return j[key].get<std::string>();
    }

    inline Cita fromJson(const nlohmann::json& j) {
        Cita c;
        c.id         = j.value("id_cita",     0);
        c.idExterno  = jsonStr(j, "id_externo");
        c.idPaciente = j.value("id_paciente", 0);
        c.idMedico   = j.value("id_medico",   0);
        c.fechaHora  = jsonStr(j, "fecha_hora");
        c.motivo     = jsonStr(j, "motivo");
        const auto est = jsonStr(j, "estado");
        c.estado     = estadoCitaFromString(est.empty() ? "AGENDADA" : est);
        return c;
    }

    inline nlohmann::json toJson(const Cita& c) {
        nlohmann::json j;
        j["id_externo"]  = c.idExterno;
        j["id_paciente"] = c.idPaciente;
        j["id_medico"]   = c.idMedico;
        j["fecha_hora"]  = c.fechaHora;
        j["motivo"]      = c.motivo;
        j["estado"]      = estadoCitaToString(c.estado);
        return j;
    }

    inline nlohmann::json responseToJson(const CitaResponse& r) {
        return {
            {"id",          r.id},
            {"id_externo",  r.idExterno},
            {"id_paciente", r.idPaciente},
            {"id_medico",   r.idMedico},
            {"fecha_hora",  r.fechaHora},
            {"motivo",      r.motivo},
            {"estado",      r.estado}
        };
    }

} // namespace CitaMapper
