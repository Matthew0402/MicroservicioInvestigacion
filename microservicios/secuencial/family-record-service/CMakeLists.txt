cmake_minimum_required(VERSION 3.16)
project(family-record-service VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Fuentes ───────────────────────────────────────────────────────────────────
add_executable(family-record-service
    src/main.cpp
    src/application/FichaFamiliarService.cpp
    src/infrastructure/FichaFamiliarRepositoryImpl.cpp
    src/infrastructure/RabbitFichaPublisher.cpp
    src/infrastructure/TelemetryService.cpp    # NUEVO: telemetría Q1 secuencial
)

# ── Include dirs ──────────────────────────────────────────────────────────────
target_include_directories(family-record-service PRIVATE
    src
    ${CMAKE_SOURCE_DIR}/vendor
)

# ── Flags de compilación ──────────────────────────────────────────────────────
target_compile_options(family-record-service PRIVATE
    $<$<CONFIG:Release>:-O2 -DNDEBUG>      # O2 para baseline justo (no march=native)
    $<$<CONFIG:Debug>:-O0 -g>
    $<$<CONFIG:RelWithDebInfo>:-O2 -g -pg> # -pg para gprof
)

# ── OpenMP EXPLÍCITAMENTE DESACTIVADO ─────────────────────────────────────────
# La versión secuencial nunca define OPENMP_ENABLED.
# Esto garantiza que los #ifdef OPENMP_ENABLED en el código sean siempre false.

# ── RabbitMQ ──────────────────────────────────────────────────────────────────
option(USE_SYSTEM_RABBITMQ "Usar rabbitmq-c del sistema" OFF)
if(USE_SYSTEM_RABBITMQ)
    target_link_libraries(family-record-service PRIVATE shared rabbitmq)
else()
    target_include_directories(family-record-service PRIVATE
        ${CMAKE_SOURCE_DIR}/vendor/rabbitmq-c/include/rabbitmq-c
    )
    target_link_libraries(family-record-service PRIVATE shared rabbitmq-static)
endif()

# ── Threads (requerido por TelemetryService::monitorThread_) ─────────────────
find_package(Threads REQUIRED)
target_link_libraries(family-record-service PRIVATE Threads::Threads)

# ── Filesystem (C++17/20 en GCC < 9 requiere -lstdc++fs) ─────────────────────
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
   CMAKE_CXX_COMPILER_VERSION VERSION_LESS "9.0")
    target_link_libraries(family-record-service PRIVATE stdc++fs)
endif()

message(STATUS "[secuencial] family-record-service v${PROJECT_VERSION} — SIN OpenMP")

# ── Pruebas (Tarea Experimental 1 — el servicio no tenia ninguna) ────────────
# Solo depende de application/FichaFamiliarService.cpp + dobles en memoria de
# domain/ (tests/fakes.hpp); no requiere PostgREST ni RabbitMQ reales.
option(BUILD_FAMILY_RECORD_TESTS "Compilar pruebas de family-record-service" ON)
if(BUILD_FAMILY_RECORD_TESTS)
    enable_testing()
    add_executable(family-record-service-tests
        tests/test_ficha_familiar_service.cpp
        src/application/FichaFamiliarService.cpp
    )
    target_include_directories(family-record-service-tests PRIVATE src tests)
    add_test(NAME family-record-service-tests COMMAND family-record-service-tests)
endif()
