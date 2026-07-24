# 05_consolidar_microservicios.R
# Proposito: consolidar los resultados en un unico resumen, SIN mezclar
#            microservicios ni versiones distintas (en esta evaluacion solo
#            hay un microservicio/commit: family-record-service @ 09a7f54).
# Entrada:  `datos`, `metrics_S1_S14` (objeto en memoria de 04_)
# Salida:   software_quality/r_outputs/software_quality_summary_R.csv

if (!exists("metrics_S1_S14")) source("04_calcular_metricas_S1_S14.R")
source("config.R", local = FALSE)

software_quality_summary_R <- cbind(
  microservicio = MICROSERVICIO,
  commit = COMMIT_HASH,
  metrics_S1_S14
)

out_path <- file.path(OUTPUT_DIR, "software_quality_summary_R.csv")
write.csv(software_quality_summary_R, out_path, row.names = FALSE)
message("[05_consolidar_microservicios] Consolidado (1 microservicio, 1 commit): ", out_path)

# Nota de diseno: si en una iteracion futura se evaluara mas de un microservicio,
# este script recibiria una lista de objetos `metrics_S1_S14` (uno por servicio)
# y los apilaria con rbind() preservando la columna `microservicio`/`commit`,
# nunca promediando ni agregando metricas entre servicios heterogeneos
# (regla de validacion 3 de CLAUDE.md).
