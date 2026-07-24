cmake_minimum_required(VERSION 3.8)
project(agendamiento-service)

# ── Fuentes ──────────────────────────────────────────────────────────────────
add_executable(agendamiento-service
    src/main.cpp
    src/application/CitaService.cpp
    src/infrastructure/CitaRepositoryImpl.cpp
    src/infrastructure/RabbitCitaPublisher.cpp
)

# ── Estándar C++ ─────────────────────────────────────────────────────────────
set_property(TARGET agendamiento-service PROPERTY CXX_STANDARD 20)

# ── Include dirs ──────────────────────────────────────────────────────────────
target_include_directories(agendamiento-service PRIVATE
    src
    ${CMAKE_SOURCE_DIR}/vendor
)

# ── Dependencias ──────────────────────────────────────────────────────────────
if(USE_SYSTEM_RABBITMQ)
    # Sistema (Docker/Ubuntu): headers en /usr/include/amqp.h
    target_link_libraries(agendamiento-service PRIVATE shared rabbitmq)
else()
    # Vendor local: headers en vendor/rabbitmq-c/include/rabbitmq-c/amqp.h
    target_include_directories(agendamiento-service PRIVATE
        ${CMAKE_SOURCE_DIR}/vendor/rabbitmq-c/include/rabbitmq-c
    )
    target_link_libraries(agendamiento-service PRIVATE shared rabbitmq-static)
endif()
