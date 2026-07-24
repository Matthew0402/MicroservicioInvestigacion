cmake_minimum_required(VERSION 3.8)
project(medico-service)

add_executable(medico-service
    src/main.cpp
    src/application/MedicoService.cpp
    src/infrastructure/MedicoRepositoryImpl.cpp
    src/infrastructure/CitaEventConsumer.cpp
)

set_property(TARGET medico-service PROPERTY CXX_STANDARD 20)

target_include_directories(medico-service PRIVATE
    src
    ${CMAKE_SOURCE_DIR}/vendor
)

if(USE_SYSTEM_RABBITMQ)
    target_link_libraries(medico-service PRIVATE shared rabbitmq)
else()
    target_include_directories(medico-service PRIVATE
        ${CMAKE_SOURCE_DIR}/vendor/rabbitmq-c/include/rabbitmq-c
    )
    target_link_libraries(medico-service PRIVATE shared rabbitmq-static)
endif()
