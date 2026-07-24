cmake_minimum_required(VERSION 3.8)
project(pacientes-service)

add_executable(pacientes-service
    src/main.cpp
    src/application/PacienteService.cpp
    src/infrastructure/PacienteRepositoryImpl.cpp
    src/infrastructure/CitaEventConsumer.cpp
)

set_property(TARGET pacientes-service PROPERTY CXX_STANDARD 20)

target_include_directories(pacientes-service PRIVATE
    src
    ${CMAKE_SOURCE_DIR}/vendor
)

if(USE_SYSTEM_RABBITMQ)
    target_link_libraries(pacientes-service PRIVATE shared rabbitmq)
else()
    target_include_directories(pacientes-service PRIVATE
        ${CMAKE_SOURCE_DIR}/vendor/rabbitmq-c/include/rabbitmq-c
    )
    target_link_libraries(pacientes-service PRIVATE shared rabbitmq-static)
endif()
