# 06_generar_tablas.R
# Proposito: generar tablas en formato Markdown a partir de los datos consolidados,
#            listas para incrustar en el informe tecnico LaTeX/Markdown.
# Entrada:  `datos`, `software_quality_summary_R`
# Salida:   software_quality/r_outputs/tables/*.md

suppressPackageStartupMessages(library(knitr))

if (!exists("software_quality_summary_R")) source("05_consolidar_microservicios.R")
source("config.R", local = FALSE)

escribir_tabla_md <- function(df, nombre_archivo, titulo) {
  ruta <- file.path(TABLES_DIR, nombre_archivo)
  con <- file(ruta, "w", encoding = "UTF-8")
  writeLines(paste0("## ", titulo), con)
  writeLines("", con)
  writeLines(knitr::kable(df, format = "pipe"), con)
  close(con)
  message("[06_generar_tablas] Tabla escrita: ", ruta)
}

escribir_tabla_md(software_quality_summary_R, "tabla_S1_S14.md",
                   "Resumen de variables S1-S14 — family-record-service")

escribir_tabla_md(datos$coverage_report, "tabla_cobertura.md",
                   "Cobertura de pruebas (S9) por componente")

escribir_tabla_md(datos$functional_correctness_matrix %>%
                     dplyr::select(caso_id, endpoint, metodo, tipo_caso, aprobado),
                   "tabla_correctitud_funcional.md",
                   "Correctitud funcional (S10) por caso de prueba")

escribir_tabla_md(datos$static_security_report %>%
                     dplyr::filter(!is.na(id), !grepl("^RESUMEN", id)) %>%
                     dplyr::select(id, componente, cwe, severidad, estado),
                   "tabla_seguridad_estatica.md",
                   "Hallazgos de seguridad estatica (S7)")

escribir_tabla_md(datos$dynamic_security_zap_report %>%
                     dplyr::filter(!is.na(alerta), !grepl("^RESUMEN", alerta)) %>%
                     dplyr::select(alerta, riesgo, confianza, conteo_instancias),
                   "tabla_seguridad_dinamica.md",
                   "Alertas de seguridad dinamica OWASP ZAP (S8)")

escribir_tabla_md(datos$architecture_quality_review %>%
                     dplyr::select(criterio, frontera, cumple),
                   "tabla_arquitectura.md",
                   "Conformidad arquitectonica (A1)")

escribir_tabla_md(datos$software_risk_matrix %>%
                     dplyr::select(id_riesgo, componente, severidad, prioridad, estado),
                   "tabla_riesgos.md",
                   "Matriz de riesgos priorizada")

message("[06_generar_tablas] Todas las tablas generadas en: ", TABLES_DIR)
