# eHealth System

Sistema de gestión de citas hospitalarias.

## Stack tecnológico

| Capa | Tecnología |
|---|---|
| Lenguaje | C/C++ |
| Build | CMake 3.8+ + Ninja |
| HTTP | cpp-httplib (single-header) |
| JSON | nlohmann/json (single-header) |
| Base de datos | PostgreSQL 15 |
| API REST a BD | PostgREST v12 |
| Mensajería | RabbitMQ 3 + rabbitmq-c |
| API Gateway | Traefik v3 |
| Contenedores | Docker / Docker Compose |
| Arquitectura | Hexagonal (domain / application / infrastructure) |

## Levantar el sistema

```bash
docker compose up --build
```

| URL | Descripción |
|---|---|
| `http://localhost` | API Gateway (Traefik) |
| `http://localhost:8080` | Traefik Dashboard |
| `http://localhost:15672` | RabbitMQ Management (`guest` / `guest`) |

---

## Estructura del proyecto

```
│
├── CMakeLists.txt                      # orquesta: shared + 3 servicios
├── CMakePresets.json
├── docker-compose.yml                  # Traefik + Postgres + PostgREST + RabbitMQ
├── schema.sql                          # todas las tablas de los 3 servicios
│
├── traefik/
│   └── traefik.yml                     # entrypoints :80 + dashboard :8080
│
├── vendor/
│   ├── httplib.h                       # servidor/cliente HTTP single-header
│   ├── json.hpp                        # JSON single-header
│   └── rabbitmq-c/                     # cliente AMQP, compila como static lib
│
├── shared/
│   ├── CMakeLists.txt
│   └── include/
│       ├── HttpHelpers.hpp             # jsonOk() / jsonError() / parseBody()
│       ├── PostgRestClient.hpp         # GET/POST/PATCH/DELETE → PostgREST via HTTP
│       └── AmqpConnection.hpp          # abrir/cerrar conexión RabbitMQ, publish, consume
│
├── agendamiento-service/               # :8081 — solo PUBLICA eventos, no consume
│   ├── CMakeLists.txt
│   └── src/
│       ├── main.cpp                    # crea PostgRestClient + AmqpConnection → monta svr → svr.listen(8081)
│       │
│       ├── domain/
│       │   ├── Cita.hpp                # struct Cita: campos + validate() + esModificable()
│       │   ├── EstadoCita.hpp          # enum: AGENDADA|CONFIRMADA|MODIFICADA|ANULADA
│       │   ├── CitaRepository.hpp      # interfaz pura: guardar/buscar/actualizar/eliminar
│       │   └── CitaEventPublisher.hpp  # interfaz pura: publicar(Cita, evento)
│       │
│       ├── application/
│       │   ├── CitaService.hpp         # interfaz del servicio de aplicación
│       │   ├── CitaService.cpp         # lógica: idempotencia + solapamiento horarios + llama repo + publica
│       │   ├── CitaRequest.hpp         # DTO entrada: datos para agendar/modificar/anular
│       │   └── CitaResponse.hpp        # DTO salida: lo que devuelve la API
│       │
│       └── infrastructure/
│           ├── CitaController.hpp      # registra rutas HTTP en svr: POST/GET/PATCH/DELETE /citas
│           ├── CitaRepositoryImpl.hpp  # declaración de la implementación del repositorio
│           ├── CitaRepositoryImpl.cpp  # implementa CitaRepository usando PostgRestClient
│           ├── RabbitCitaPublisher.hpp # declaración del publicador de eventos
│           ├── RabbitCitaPublisher.cpp # implementa CitaEventPublisher → publica en citas.exchange
│           ├── CitaMapper.hpp          # convierte Cita ↔ json ↔ CitaResponse
│           ├── RabbitConfig.hpp        # constantes: exchange, routing keys (citas.cita-agendada etc)
│           └── ExceptionHandler.hpp    # wrap try-catch en handlers → jsonError + código HTTP
│
├── pacientes-service/                  # :8082 — CRUD pacientes + CONSUME eventos de citas
│   ├── CMakeLists.txt
│   └── src/
│       ├── main.cpp                    # crea deps → monta svr → lanza std::thread(CitaEventConsumer) → svr.listen(8082)
│       │
│       ├── domain/
│       │   ├── Paciente.hpp            # struct Paciente: campos + getNombreCompleto() + esActivo()
│       │   ├── EstadoPaciente.hpp      # enum: ACTIVO|INACTIVO|SUSPENDIDO
│       │   └── PacienteRepository.hpp  # interfaz pura
│       │
│       ├── application/
│       │   ├── PacienteService.hpp     # interfaz del servicio de aplicación
│       │   ├── PacienteService.cpp     # CRUD + búsqueda por DNI + cambio de estado
│       │   ├── PacienteRequest.hpp
│       │   └── PacienteResponse.hpp
│       │
│       └── infrastructure/
│           ├── PacienteController.hpp      # rutas HTTP /pacientes
│           ├── PacienteRepositoryImpl.hpp  # declaración de la implementación del repositorio
│           ├── PacienteRepositoryImpl.cpp  # PostgRestClient
│           ├── CitaEventConsumer.hpp       # declaración del consumidor de eventos
│           ├── CitaEventConsumer.cpp       # thread bloqueante: consume citas.* → registra historial
│           ├── PacienteMapper.hpp
│           ├── RabbitConfig.hpp            # pacientes.queue | binding: citas.*
│           └── ExceptionHandler.hpp
│
└── medico-service/                     # :8083 — CRUD médicos + CONSUME citas agendadas
    ├── CMakeLists.txt
    └── src/
        ├── main.cpp                    # crea deps → monta svr → lanza std::thread(CitaEventConsumer) → svr.listen(8083)
        │
        ├── domain/
        │   ├── Medico.hpp              # struct Medico: campos + getDisponibilidad() + validate()
        │   ├── EstadoMedico.hpp        # enum: ACTIVO|INACTIVO|VACACIONES|SUSPENDIDO
        │   └── MedicoRepository.hpp    # interfaz pura
        │
        ├── application/
        │   ├── MedicoService.hpp       # interfaz del servicio de aplicación
        │   ├── MedicoService.cpp       # CRUD + disponibilidad por especialidad + cambio estado
        │   ├── MedicoRequest.hpp
        │   └── MedicoResponse.hpp
        │
        └── infrastructure/
            ├── MedicoController.hpp        # rutas HTTP /medicos
            ├── MedicoRepositoryImpl.hpp    # declaración de la implementación del repositorio
            ├── MedicoRepositoryImpl.cpp    # PostgRestClient
            ├── CitaEventConsumer.hpp       # declaración del consumidor de eventos
            ├── CitaEventConsumer.cpp       # thread bloqueante: consume citas.cita-agendada → bloquea agenda
            ├── MedicoMapper.hpp
            ├── RabbitConfig.hpp            # medicos.queue | binding: citas.cita-agendada
            └── ExceptionHandler.hpp
```

## Endpoints disponibles

| Método | Ruta | Descripción |
|---|---|---|
| POST | `/medicos` | Crear médico |
| GET | `/medicos` | Listar todos |
| GET | `/medicos?especialidad=X` | Filtrar por especialidad |
| GET | `/medicos?disponibles=true` | Solo disponibles |
| GET | `/medicos/:id` | Buscar por ID |
| PATCH | `/medicos/:id` | Actualizar datos |
| PATCH | `/medicos/:id/estado` | Cambiar estado |
| DELETE | `/medicos/:id` | Eliminar |
| POST | `/pacientes` | Crear paciente |
| GET | `/pacientes` | Listar todos |
| GET | `/pacientes?dni=X` | Buscar por DNI |
| GET | `/pacientes/:id` | Buscar por ID |
| PATCH | `/pacientes/:id` | Actualizar datos |
| PATCH | `/pacientes/:id/estado` | Cambiar estado |
| DELETE | `/pacientes/:id` | Eliminar |
| POST | `/citas` | Agendar cita (idempotente por `id_externo`) |
| GET | `/citas` | Listar todas |
| GET | `/citas/:id` | Buscar por ID |
| PATCH | `/citas/:id` | Modificar (solo si AGENDADA o CONFIRMADA) |
| DELETE | `/citas/:id` | Anular |
