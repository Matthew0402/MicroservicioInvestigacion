# config.R
# Configuracion centralizada de rutas y constantes para el pipeline de R.
# NO contiene datos ilustrativos; solo rutas y parametros de ejecucion.

# Raiz del proyecto (se asume que R se ejecuta con working directory = scripts_R/,
# o se sobreescribe PROJECT_ROOT via variable de entorno al invocar Rscript).
PROJECT_ROOT <- Sys.getenv("PROJECT_ROOT", unset = normalizePath(file.path(getwd(), "..")))

SQ_DIR       <- file.path(PROJECT_ROOT, "software_quality")
EVIDENCE_DIR <- file.path(SQ_DIR, "evidence")
OUTPUT_DIR   <- file.path(SQ_DIR, "r_outputs")
TABLES_DIR   <- file.path(OUTPUT_DIR, "tables")
FIGURES_DIR  <- file.path(OUTPUT_DIR, "figures")

dir.create(OUTPUT_DIR,  showWarnings = FALSE, recursive = TRUE)
dir.create(TABLES_DIR,  showWarnings = FALSE, recursive = TRUE)
dir.create(FIGURES_DIR, showWarnings = FALSE, recursive = TRUE)

MICROSERVICIO <- "family-record-service"
COMMIT_HASH   <- "09a7f54033f4f71ae8dc7a70707d8f8a93226893"

# Umbrales del quality gate (deben coincidir con software_quality/quality_gate_rules.json,
# seccion 13 de CLAUDE.md). Se repiten aqui en forma numerica para graficar bandas de referencia.
UMBRAL_S10_ACEPTABLE   <- 95
UMBRAL_S10_WARNING_MIN <- 90
UMBRAL_S9_ACEPTABLE    <- 70
UMBRAL_S9_WARNING_MIN  <- 50
UMBRAL_S5_ACEPTABLE    <- 10
UMBRAL_S5_WARNING_MAX  <- 20
UMBRAL_S3_ACEPTABLE    <- 15
UMBRAL_S3_WARNING_MAX  <- 30

# Paletas de color estables (no dependen de un tema externo)
COLOR_ACEPTABLE <- "#2E7D32"
COLOR_WARNING   <- "#F9A825"
COLOR_CRITICO   <- "#C62828"
COLOR_NEUTRO    <- "#455A64"

message("[config.R] PROJECT_ROOT = ", PROJECT_ROOT)
message("[config.R] SQ_DIR       = ", SQ_DIR)
