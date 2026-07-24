cmake_minimum_required(VERSION 3.8)

if(POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("ehealthSystem")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --------------------------------------------------------------------------
# Vendor: rabbitmq-c
# Clonar con: git clone https://github.com/alanxz/rabbitmq-c vendor/rabbitmq-c
# En Docker se usa librabbitmq-dev del sistema con -DUSE_SYSTEM_RABBITMQ=ON
# --------------------------------------------------------------------------
option(USE_SYSTEM_RABBITMQ "Usar rabbitmq-c instalado en el sistema" OFF)

if(NOT USE_SYSTEM_RABBITMQ)
    set(RABBITMQ_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
    set(RABBITMQ_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(RABBITMQ_BUILD_TOOLS    OFF CACHE BOOL "" FORCE)
    set(BUILD_SHARED_LIBS       OFF CACHE BOOL "" FORCE)
    set(ENABLE_SSL_SUPPORT      OFF CACHE BOOL "" FORCE)
    add_subdirectory(vendor/rabbitmq-c)
endif()

# Librería compartida (headers reutilizables entre servicios)
add_subdirectory(shared)

# Microservicios
add_subdirectory(agendamiento-service)
add_subdirectory(pacientes-service)
add_subdirectory(medico-service)

# Compilación condicional para el nuevo servicio
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/family-record-service")
    add_subdirectory(family-record-service)
endif()

