#pragma once
#include "json.hpp"
#include "domain/FichaFamiliar.hpp"
#include "application/FichaFamiliarResponse.hpp"

// ─── Conversiones FichaFamiliar ↔ JSON (PostgREST) ↔ FichaFamiliarResponse ──
namespace FichaFamiliarMapper {

    // Extrae un string de forma segura (devuelve "" si el campo es null o ausente)
    inline std::string jsonStr(const nlohmann::json& j, const std::string& key) {
        if (!j.contains(key) || j[key].is_null()) return "";
        return j[key].get<std::string>();
    }

    // JSON de PostgREST → entidad de dominio
    inline FichaFamiliar fromJson(const nlohmann::json& j) {
        FichaFamiliar f;
        f.id            = jsonStr(j, "id");
        f.numeroFicha   = jsonStr(j, "numero_ficha");
        f.nombreFamilia = jsonStr(j, "nombre_familia");
        f.jefeHogar     = jsonStr(j, "jefe_hogar");
        f.direccion     = jsonStr(j, "direccion");
        f.fechaCreacion = jsonStr(j, "fecha_creacion");
        return f;
    }

    // Entidad de dominio → JSON para INSERT/PATCH en PostgREST
    // No incluye 'id' ni 'fecha_creacion' (los genera la BD)
    inline nlohmann::json toJson(const FichaFamiliar& f) {
        nlohmann::json j;
        j["numero_ficha"]   = f.numeroFicha;
        j["nombre_familia"] = f.nombreFamilia;
        j["jefe_hogar"]     = f.jefeHogar;
        j["direccion"]      = f.direccion;
        return j;
    }

    // DTO de respuesta → JSON para el cliente HTTP
    inline nlohmann::json responseToJson(const FichaFamiliarResponse& r) {
        return {
            {"id",              r.id},
            {"numero_ficha",    r.numeroFicha},
            {"nombre_familia",  r.nombreFamilia},
            {"jefe_hogar",      r.jefeHogar},
            {"direccion",       r.direccion},
            {"fecha_creacion",  r.fechaCreacion}
        };
    }

} // namespace FichaFamiliarMapper
