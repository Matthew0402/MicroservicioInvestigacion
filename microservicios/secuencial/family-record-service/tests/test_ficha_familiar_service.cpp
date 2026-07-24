#include "test_harness.hpp"
#include "fakes.hpp"
#include "application/FichaFamiliarService.hpp"

#include <memory>

// Primera suite de pruebas automatizadas del servicio (Tarea Experimental 1,
// Grupo 1). Cubre application/FichaFamiliarService.cpp usando dobles en
// memoria de los puertos de dominio (FichaFamiliarRepository,
// FichaEventPublisher), sin PostgREST ni RabbitMQ reales.
//
// Nota importante: el test "eliminar_repoFalla_retornaFalse" prueba que
// FichaFamiliarService::eliminar() SI propaga correctamente el bool del
// repositorio. El defecto conocido (DELETE /fichas/:id siempre responde 200)
// esta en infrastructure/FichaFamiliarController.hpp, que descarta ese bool
// -- fuera del alcance de esta suite de application/, documentado en
// software_quality/architecture_quality_review.csv.

int main() {
    // ---- crear(): nueva ficha ----
    {
        auto repo = std::make_shared<FakeFichaFamiliarRepository>();
        auto pub = std::make_shared<FakeFichaEventPublisher>();
        FichaFamiliarService service(repo, pub);

        FichaFamiliarRequest req{"F-001", "Familia Test", "Jefe Test", "Dir Test"};
        auto resp = service.crear(req);

        CHECK(!resp.id.empty(), "crear(): asigna un id");
        CHECK(resp.numeroFicha == "F-001", "crear(): numeroFicha correcto en la respuesta");
        CHECK(repo->guardarCallCount == 1, "crear(): llama guardar() exactamente una vez");
        CHECK(pub->publicados.size() == 1, "crear(): publica exactamente un evento");
        CHECK(pub->publicados[0].second == "ficha-creada", "crear(): evento publicado es 'ficha-creada'");
    }

    // ---- crear(): idempotencia con numero_ficha existente ----
    {
        auto repo = std::make_shared<FakeFichaFamiliarRepository>();
        auto pub = std::make_shared<FakeFichaEventPublisher>();
        FichaFamiliarService service(repo, pub);

        service.crear({"F-002", "Familia A", "Jefe A", "Dir A"});
        auto resp2 = service.crear({"F-002", "Familia B (ignorado)", "Jefe B", "Dir B"});

        CHECK(repo->guardarCallCount == 1, "crear(): idempotente -- NO guarda una segunda vez");
        CHECK(pub->publicados.size() == 1, "crear(): idempotente -- NO publica un segundo evento");
        CHECK(resp2.nombreFamilia == "Familia A", "crear(): idempotente -- retorna la ficha ORIGINAL, no la nueva");
    }

    // ---- crear(): validacion rechaza campos vacios ----
    {
        auto repo = std::make_shared<FakeFichaFamiliarRepository>();
        auto pub = std::make_shared<FakeFichaEventPublisher>();
        FichaFamiliarService service(repo, pub);

        bool threw = false;
        try {
            service.crear({"", "Familia", "Jefe", "Dir"});
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        CHECK(threw, "crear(): numero_ficha vacio lanza std::invalid_argument");
        CHECK(repo->guardarCallCount == 0, "crear(): validacion fallida NO llega a guardar()");
    }

    // ---- actualizar(): existente, actualizacion parcial ----
    {
        auto repo = std::make_shared<FakeFichaFamiliarRepository>();
        auto pub = std::make_shared<FakeFichaEventPublisher>();
        FichaFamiliarService service(repo, pub);

        auto created = service.crear({"F-003", "Familia Original", "Jefe Original", "Dir Original"});
        auto updated = service.actualizar(created.id, {"", "Familia Nueva", "", ""});

        CHECK(updated.nombreFamilia == "Familia Nueva", "actualizar(): sobreescribe campo no vacio");
        CHECK(updated.jefeHogar == "Jefe Original", "actualizar(): preserva campo vacio en el request (jefeHogar)");
        CHECK(updated.direccion == "Dir Original", "actualizar(): preserva campo vacio en el request (direccion)");
        CHECK(updated.numeroFicha == "F-003", "actualizar(): numero_ficha nunca cambia");
        CHECK(pub->publicados.back().second == "ficha-actualizada", "actualizar(): publica evento 'ficha-actualizada'");
    }

    // ---- actualizar(): id inexistente ----
    {
        auto repo = std::make_shared<FakeFichaFamiliarRepository>();
        auto pub = std::make_shared<FakeFichaEventPublisher>();
        FichaFamiliarService service(repo, pub);

        bool threw = false;
        try {
            service.actualizar("no-existe", {"", "X", "", ""});
        } catch (const std::runtime_error&) {
            threw = true;
        }
        CHECK(threw, "actualizar(): id inexistente lanza std::runtime_error");
    }

    // ---- eliminar(): existente, repositorio confirma borrado ----
    {
        auto repo = std::make_shared<FakeFichaFamiliarRepository>();
        auto pub = std::make_shared<FakeFichaEventPublisher>();
        FichaFamiliarService service(repo, pub);

        auto created = service.crear({"F-004", "Familia D", "Jefe D", "Dir D"});
        bool result = service.eliminar(created.id);

        CHECK(result == true, "eliminar(): retorna true cuando el repositorio confirma el borrado");
        CHECK(pub->publicados.back().second == "ficha-eliminada", "eliminar(): publica 'ficha-eliminada' cuando SI se borro");
    }

    // ---- eliminar(): existente, pero el repositorio NO logra borrar ----
    // (reproduce a nivel de application/ la condicion real que dispara el
    // defecto de infrastructure/FichaFamiliarController.hpp)
    {
        auto repo = std::make_shared<FakeFichaFamiliarRepository>();
        auto pub = std::make_shared<FakeFichaEventPublisher>();
        FichaFamiliarService service(repo, pub);

        auto created = service.crear({"F-005", "Familia E", "Jefe E", "Dir E"});
        repo->eliminarReturnValue = false; // simula fallo real de DELETE en PostgREST

        bool result = service.eliminar(created.id);

        CHECK(result == false, "eliminar(): PROPAGA false cuando el repositorio no pudo borrar (el servicio es correcto)");
        CHECK(pub->publicados.size() == 1, "eliminar(): NO publica 'ficha-eliminada' si el borrado fallo (solo el evento de creacion sigue presente)");
    }

    // ---- eliminar(): id inexistente ----
    {
        auto repo = std::make_shared<FakeFichaFamiliarRepository>();
        auto pub = std::make_shared<FakeFichaEventPublisher>();
        FichaFamiliarService service(repo, pub);

        bool threw = false;
        try {
            service.eliminar("no-existe");
        } catch (const std::runtime_error&) {
            threw = true;
        }
        CHECK(threw, "eliminar(): id inexistente lanza std::runtime_error");
    }

    // ---- buscarPorId() / buscarPorNumero() ----
    {
        auto repo = std::make_shared<FakeFichaFamiliarRepository>();
        auto pub = std::make_shared<FakeFichaEventPublisher>();
        FichaFamiliarService service(repo, pub);

        auto created = service.crear({"F-006", "Familia F", "Jefe F", "Dir F"});

        auto byId = service.buscarPorId(created.id);
        CHECK(byId.numeroFicha == "F-006", "buscarPorId(): encuentra la ficha creada");

        auto byNumero = service.buscarPorNumero("F-006");
        CHECK(byNumero.id == created.id, "buscarPorNumero(): encuentra la ficha creada");

        bool threw1 = false;
        try { service.buscarPorId("no-existe"); } catch (const std::runtime_error&) { threw1 = true; }
        CHECK(threw1, "buscarPorId(): id inexistente lanza std::runtime_error");

        bool threw2 = false;
        try { service.buscarPorNumero("NO-EXISTE"); } catch (const std::runtime_error&) { threw2 = true; }
        CHECK(threw2, "buscarPorNumero(): numero inexistente lanza std::runtime_error");
    }

    // ---- listarTodas() ----
    {
        auto repo = std::make_shared<FakeFichaFamiliarRepository>();
        auto pub = std::make_shared<FakeFichaEventPublisher>();
        FichaFamiliarService service(repo, pub);

        CHECK(service.listarTodas().empty(), "listarTodas(): vacio cuando no hay fichas");

        service.crear({"F-007", "Familia G", "Jefe G", "Dir G"});
        service.crear({"F-008", "Familia H", "Jefe H", "Dir H"});

        CHECK(service.listarTodas().size() == 2, "listarTodas(): retorna las 2 fichas creadas");
    }

    return tests::finish();
}
