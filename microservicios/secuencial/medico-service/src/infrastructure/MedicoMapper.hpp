#pragma once
#include "json.hpp"
#include "domain/Medico.hpp"
#include "application/MedicoResponse.hpp"

namespace MedicoMapper {

    // j.value() lanza type_error si el campo existe pero es null en JSON;
    // esta función devuelve "" en ese caso.
    inline std::string jsonStr(const nlohmann::json& j, const std::string& key) {
        if (!j.contains(key) || j[key].is_null()) return "";
        return j[key].get<std::string>();
    }

    inline Medico fromJson(const nlohmann::json& j) {
        Medico m;
        m.id              = j.value("id_medico",    0);
        m.nombres         = jsonStr(j, "nombres");
        m.apellidos       = jsonStr(j, "apellidos");
        m.dni             = jsonStr(j, "dni");
        m.correo          = jsonStr(j, "correo");
        m.telefono        = jsonStr(j, "telefono");
        m.especialidad    = jsonStr(j, "especialidad");
        m.estado          = estadoMedicoFromString(jsonStr(j, "estado").empty() ? "ACTIVO" : jsonStr(j, "estado"));
        m.fechaNacimiento = jsonStr(j, "fecha_nacimiento");
        m.sexo            = jsonStr(j, "sexo");
        return m;
    }

    inline nlohmann::json toJson(const Medico& m) {
        nlohmann::json j;
        j["nombres"]      = m.nombres;
        j["apellidos"]    = m.apellidos;
        j["dni"]          = m.dni;
        j["correo"]       = m.correo;
        j["especialidad"] = m.especialidad;
        j["estado"]       = estadoMedicoToString(m.estado);
        // Campos opcionales: solo incluir si no están vacíos
        if (!m.telefono.empty())        j["telefono"]         = m.telefono;
        if (!m.fechaNacimiento.empty()) j["fecha_nacimiento"] = m.fechaNacimiento;
        if (!m.sexo.empty())            j["sexo"]             = m.sexo;
        return j;
    }

    inline nlohmann::json responseToJson(const MedicoResponse& r) {
        return {
            {"id",              r.id},
            {"nombres",         r.nombres},
            {"apellidos",       r.apellidos},
            {"nombre_completo", r.nombreCompleto},
            {"dni",             r.dni},
            {"correo",          r.correo},
            {"telefono",        r.telefono},
            {"especialidad",    r.especialidad},
            {"estado",          r.estado},
            {"disponible",      r.disponible},
            {"fecha_nacimiento",r.fechaNacimiento},
            {"sexo",            r.sexo}
        };
    }

} // namespace MedicoMapper
