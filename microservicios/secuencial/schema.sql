-- ============================================================
-- Schema hospitalario — usado por PostgREST (3 instancias)
-- Ejecutado automáticamente al iniciar el contenedor postgres
-- ============================================================

-- ===== MÉDICOS =====
CREATE TABLE IF NOT EXISTS medicos (
    id_medico        SERIAL       PRIMARY KEY,
    nombres          VARCHAR(100) NOT NULL,
    apellidos        VARCHAR(100) NOT NULL,
    dni              VARCHAR(20)  UNIQUE NOT NULL,
    correo           VARCHAR(100) UNIQUE NOT NULL,
    telefono         VARCHAR(20),
    especialidad     VARCHAR(100) NOT NULL,
    estado           VARCHAR(20)  NOT NULL DEFAULT 'ACTIVO',   -- ACTIVO|INACTIVO|VACACIONES|SUSPENDIDO
    fecha_nacimiento DATE,
    sexo             VARCHAR(10),
    created_at       TIMESTAMP    NOT NULL DEFAULT NOW()
);

-- ===== PACIENTES =====
CREATE TABLE IF NOT EXISTS pacientes (
    id_paciente      SERIAL       PRIMARY KEY,
    nombres          VARCHAR(100) NOT NULL,
    apellidos        VARCHAR(100) NOT NULL,
    dni              VARCHAR(20)  UNIQUE NOT NULL,
    correo           VARCHAR(100) UNIQUE,
    telefono         VARCHAR(20),
    estado           VARCHAR(20)  NOT NULL DEFAULT 'ACTIVO',   -- ACTIVO|INACTIVO|SUSPENDIDO
    fecha_nacimiento DATE,
    sexo             VARCHAR(10),
    created_at       TIMESTAMP    NOT NULL DEFAULT NOW()
);

-- ===== CITAS =====
CREATE TABLE IF NOT EXISTS citas (
    id_cita          SERIAL       PRIMARY KEY,
    id_externo       UUID         UNIQUE NOT NULL,              -- para idempotencia
    id_paciente      INT          NOT NULL REFERENCES pacientes(id_paciente),
    id_medico        INT          NOT NULL REFERENCES medicos(id_medico),
    fecha_hora       TIMESTAMP    NOT NULL,
    motivo           TEXT,
    estado           VARCHAR(20)  NOT NULL DEFAULT 'AGENDADA', -- AGENDADA|CONFIRMADA|MODIFICADA|ANULADA
    created_at       TIMESTAMP    NOT NULL DEFAULT NOW(),
    updated_at       TIMESTAMP    NOT NULL DEFAULT NOW()
);

-- ===== ROL PostgREST =====
DO $$
BEGIN
    CREATE ROLE web_anon NOLOGIN;
EXCEPTION WHEN duplicate_object THEN
    RAISE NOTICE 'Role web_anon ya existe, omitiendo.';
END$$;

GRANT USAGE  ON SCHEMA public TO web_anon;

GRANT SELECT, INSERT, UPDATE, DELETE ON medicos   TO web_anon;
GRANT SELECT, INSERT, UPDATE, DELETE ON pacientes TO web_anon;
GRANT SELECT, INSERT, UPDATE, DELETE ON citas     TO web_anon;

GRANT ALL ON SEQUENCE medicos_id_medico_seq     TO web_anon;
GRANT ALL ON SEQUENCE pacientes_id_paciente_seq TO web_anon;
GRANT ALL ON SEQUENCE citas_id_cita_seq         TO web_anon;

-- ===== FICHA FAMILIAR DIGITAL =====
CREATE TABLE IF NOT EXISTS ficha_familiar (
    id              UUID         PRIMARY KEY DEFAULT gen_random_uuid(),
    numero_ficha    VARCHAR(50)  UNIQUE NOT NULL,
    nombre_familia  VARCHAR(100) NOT NULL,
    jefe_hogar      VARCHAR(150) NOT NULL,
    direccion       TEXT         NOT NULL,
    fecha_creacion  TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP
);

GRANT SELECT, INSERT, UPDATE, DELETE ON ficha_familiar TO web_anon;
