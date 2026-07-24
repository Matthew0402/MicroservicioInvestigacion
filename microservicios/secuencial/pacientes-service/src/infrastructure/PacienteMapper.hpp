#pragma once
#include "json.hpp"
#include "domain/Paciente.hpp"
#include "application/PacienteResponse.hpp"

namespace PacienteMapper {

    inline std::string jsonStr(const nlohmann::json& j, const std::string& key) {
        if (!j.contains(key) || j[key].is_null()) return "";
        return j[key].get<std::string>();
    }

    inline Paciente fromJson(const nlohmann::json& j) {
        Paciente p;
        p.id              = j.value("id_paciente", 0);
        p.nombres         = jsonStr(j, "nombres");
        p.apellidos       = jsonStr(j, "apellidos");
        p.dni             = jsonStr(j, "dni");
        p.correo          = jsonStr(j, "correo");
        p.telefono        = jsonStr(j, "telefono");
        p.estado          = estadoPacienteFromString(jsonStr(j, "estado").empty() ? "ACTIVO" : jsonStr(j, "estado"));
        p.fechaNacimiento = jsonStr(j, "fecha_nacimiento");
        p.sexo            = jsonStr(j, "sexo");
        return p;
    }

    inline nlohmann::json toJson(const Paciente& p) {
        nlohmann::json j;
        j["nombres"]   = p.nombres;
        j["apellidos"] = p.apellidos;
        j["dni"]       = p.dni;
        j["correo"]    = p.correo;
        j["estado"]    = estadoPacienteToString(p.estado);
        // Campos opcionales: solo incluir si no están vacíos
        if (!p.telefono.empty())        j["telefono"]         = p.telefono;
        if (!p.fechaNacimiento.empty()) j["fecha_nacimiento"] = p.fechaNacimiento;
        if (!p.sexo.empty())            j["sexo"]             = p.sexo;
        return j;
    }

    inline nlohmann::json responseToJson(const PacienteResponse& r) {
        return {
            {"id",              r.id},
            {"nombres",         r.nombres},
            {"apellidos",       r.apellidos},
            {"nombre_completo", r.nombreCompleto},
            {"dni",             r.dni},
            {"correo",          r.correo},
            {"telefono",        r.telefono},
            {"estado",          r.estado},
            {"fecha_nacimiento",r.fechaNacimiento},
            {"sexo",            r.sexo}
        };
    }

} // namespace PacienteMapper
