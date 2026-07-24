# Build reproducible — family-record-service

Commit evaluado: `09a7f54033f4f71ae8dc7a70707d8f8a93226893` (rama `master`, repo local `microservicios/secuencial`).

## Imagen de toolchain

Construida una sola vez a partir de `Dockerfile.qa-toolchain` (este mismo directorio):

```bash
docker build -t qa-toolchain:22.04 -f software_quality/evidence/build/Dockerfile.qa-toolchain software_quality/evidence/build
```

Contiene: cmake 3.22.1, ninja 1.10.1, g++/gcc 11.4.0 (Ubuntu 22.04), clang-tidy, cppcheck, lcov, gcovr,
default-jre-headless (para PMD-CPD), librabbitmq-dev, libssl-dev.

## Build Release (compilación + ejecución de pruebas unitarias)

Ejecutado desde `microservicios/secuencial/` (raíz del monorepo, requerida porque el CMakeLists.txt
raíz orquesta `shared/` + los 4 microservicios y `family-record-service/CMakeLists.txt` referencia
`${CMAKE_SOURCE_DIR}/vendor`):

```bash
export MSYS_NO_PATHCONV=1   # solo necesario en Git Bash / Windows
docker run --rm -v "$(pwd)":/work -w /work qa-toolchain:22.04 bash -c '
  cmake -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release -DUSE_SYSTEM_RABBITMQ=ON
  cmake --build build-release --target family-record-service
  cmake --build build-release --target family-record-service-tests
  ./build-release/family-record-service/family-record-service-tests
'
```

Resultado (ver `build_release.log`): compilación limpia (6/6 objetos, link OK), binario
`family-record-service` (908888 bytes) y `family-record-service-tests` (78408 bytes) generados,
**27/27 verificaciones unitarias en PASS** ("Todas las verificaciones pasaron.").

Esto satisface el criterio de aceptación 2 ("El microservicio compila y ejecuta") a nivel de
compilación + suite unitaria. La ejecución end-to-end contra dependencias reales (PostgREST,
RabbitMQ) se verifica en la Fase 4 (`functional_correctness_matrix.csv`), levantando el
subconjunto necesario de `docker-compose.yml`.

## Builds adicionales (evidencia en sus respectivas fases)

- Build instrumentado para cobertura (`--coverage`, Debug) → Fase 3, `evidence/gcov_lcov/`.
- Build con sanitizers (`-fsanitize=address,undefined`, Debug) → Fase 6, `evidence/sanitizers/`.
