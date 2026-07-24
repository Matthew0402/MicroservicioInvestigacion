#pragma once
#include <unordered_map>
#include <vector>
#include "domain/FichaFamiliarRepository.hpp"
#include "domain/FichaEventPublisher.hpp"

// Dobles de prueba en memoria de los puertos de salida del dominio.
// Permiten probar FichaFamiliarService sin PostgREST ni RabbitMQ reales.

class FakeFichaFamiliarRepository : public FichaFamiliarRepository {
public:
    std::unordered_map<std::string, FichaFamiliar> byId;
    bool guardarShouldThrow = false;
    bool actualizarReturnValue = true;
    bool eliminarReturnValue = true;
    int guardarCallCount = 0;
    int eliminarCallCount = 0;

    std::optional<FichaFamiliar> buscarPorId(const std::string& id) override {
        auto it = byId.find(id);
        if (it == byId.end()) return std::nullopt;
        return it->second;
    }

    std::optional<FichaFamiliar> buscarPorNumero(const std::string& numeroFicha) override {
        for (auto& [id, f] : byId) {
            if (f.numeroFicha == numeroFicha) return f;
        }
        return std::nullopt;
    }

    std::vector<FichaFamiliar> listarTodas() override {
        std::vector<FichaFamiliar> result;
        for (auto& [id, f] : byId) result.push_back(f);
        return result;
    }

    FichaFamiliar guardar(const FichaFamiliar& ficha) override {
        guardarCallCount++;
        if (guardarShouldThrow) {
            throw std::runtime_error("FakeFichaFamiliarRepository: fallo simulado de persistencia");
        }
        FichaFamiliar saved = ficha;
        saved.id = "fake-id-" + std::to_string(byId.size() + 1);
        saved.fechaCreacion = "2026-01-01T00:00:00Z";
        byId[saved.id] = saved;
        return saved;
    }

    bool actualizar(const FichaFamiliar& ficha) override {
        if (actualizarReturnValue) byId[ficha.id] = ficha;
        return actualizarReturnValue;
    }

    bool eliminar(const std::string& id) override {
        eliminarCallCount++;
        if (eliminarReturnValue) byId.erase(id);
        return eliminarReturnValue;
    }
};

class FakeFichaEventPublisher : public FichaEventPublisher {
public:
    std::vector<std::pair<std::string, std::string>> publicados; // (id, evento)

    void publicar(const FichaFamiliar& ficha, const std::string& evento) override {
        publicados.emplace_back(ficha.id, evento);
    }
};
