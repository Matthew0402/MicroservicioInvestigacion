#pragma once
#include <string>
#include <stdexcept>
#include "httplib.h"
#include "json.hpp"

// ─────────────────────────────────────────────────────────────────────────────
// PostgRestClient
// Wrapper sobre httplib::Client para hablar con PostgREST v12.
// Cada servicio crea una instancia apuntando a su PostgREST interno.
//
// PostgREST query syntax:
//   Filtro exacto : "id_cita=eq.5"
//   Filtro like   : "nombre=ilike.*juan*"
//   Múltiples     : "estado=eq.ACTIVO&especialidad=eq.Cardiologia"
// ─────────────────────────────────────────────────────────────────────────────
class PostgRestClient {
public:
    PostgRestClient(const std::string& host, int port)
        : host_(host), port_(port) {}

    // GET /{table}?{query}  →  array JSON
    nlohmann::json getAll(const std::string& table, const std::string& query = "") {
        httplib::Client cli(host_, port_);
        std::string path = "/" + table + (query.empty() ? "" : "?" + query);
        auto res = cli.Get(path, baseHeaders());
        if (!res || res->status != 200) return nlohmann::json::array();
        return nlohmann::json::parse(res->body);
    }

    // GET /{table}?{query}&limit=1  →  objeto JSON o null
    nlohmann::json getOne(const std::string& table, const std::string& query) {
        httplib::Client cli(host_, port_);
        std::string path = "/" + table + "?" + query + "&limit=1";
        auto res = cli.Get(path, baseHeaders());
        if (!res || res->status != 200) return nullptr;
        auto arr = nlohmann::json::parse(res->body);
        if (!arr.is_array() || arr.empty()) return nullptr;
        return arr[0];
    }

    // POST /{table}  →  objeto insertado (con id generado)
    nlohmann::json insert(const std::string& table, const nlohmann::json& data) {
        httplib::Client cli(host_, port_);
        httplib::Headers h = baseHeaders();
        h.emplace("Prefer", "return=representation");
        auto res = cli.Post("/" + table, h, data.dump(), "application/json");
        if (!res || (res->status != 200 && res->status != 201)) {
            throw std::runtime_error(
                "PostgREST insert error [" + table + "]: " +
                (res ? std::to_string(res->status) + " — " + res->body : "sin respuesta"));
        }
        auto result = nlohmann::json::parse(res->body);
        if (result.is_array() && !result.empty()) return result[0];
        return result;
    }

    // PATCH /{table}?{query}  →  true si OK
    bool update(const std::string& table, const std::string& query, const nlohmann::json& data) {
        httplib::Client cli(host_, port_);
        httplib::Headers h = baseHeaders();
        h.emplace("Prefer", "return=minimal");
        auto res = cli.Patch("/" + table + "?" + query, h, data.dump(), "application/json");
        return res && (res->status == 200 || res->status == 204);
    }

    // DELETE /{table}?{query}  →  true si OK
    bool remove(const std::string& table, const std::string& query) {
        httplib::Client cli(host_, port_);
        auto res = cli.Delete("/" + table + "?" + query, baseHeaders());
        return res && (res->status == 200 || res->status == 204);
    }

private:
    std::string host_;
    int         port_;

    httplib::Headers baseHeaders() {
        return {
            {"Accept",       "application/json"},
            {"Content-Type", "application/json"}
        };
    }
};
