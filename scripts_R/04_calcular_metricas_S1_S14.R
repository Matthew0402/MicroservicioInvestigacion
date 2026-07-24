# 04_calcular_metricas_S1_S14.R
# Proposito: calcular las variables derivadas S1-S14 (y A1/A2) a partir de los
#            datos analiticos, cruzando el recalculo de 03_limpiar_y_normalizar.R
#            con los reportes fuente correspondientes.
# Entrada:  `datos`, `analitico`
# Salida:   software_quality/r_outputs/metrics_S1_S14.csv

suppressPackageStartupMessages(library(dplyr))

if (!exists("analitico")) source("03_limpiar_y_normalizar.R")
source("config.R", local = FALSE)

get_norm <- function(m) analitico$kloc_normalizado %>% filter(metrica == m) %>% pull(valor_normalizado_kloc)

# S3: complejidad
comp <- datos$complexity_report %>% filter(categoria == "propio")
s3_avg <- round(mean(as.numeric(comp$complejidad_ciclomatica)), 2)
s3_max <- max(as.numeric(comp$complejidad_ciclomatica))
s3_n_sobre_umbral <- sum(as.numeric(comp$complejidad_ciclomatica) > UMBRAL_S3_ACEPTABLE)

# S7: vulnerabilidades altas/criticas confirmadas (de static_security_report.csv,
# excluyendo filas de tipo hotspot-revisado y filas de resumen)
sec <- datos$static_security_report
s7_altas_criticas <- sec %>%
  filter(!is.na(severidad), grepl("^(ALTA|CRITICA)", severidad)) %>%
  nrow()

# S8: alertas ZAP de riesgo alto o medio
zap <- datos$dynamic_security_zap_report
s8_altas <- zap %>% filter(riesgo %in% c("High", "Medium")) %>%
  summarise(n = sum(as.numeric(conteo_instancias), na.rm = TRUE)) %>% pull(n)

# S9: cobertura de lineas (fila TOTAL_SERVICIO)
cov <- datos$coverage_report
s9_lineas <- cov %>% filter(componente == "TOTAL_SERVICIO") %>% pull(cobertura_lineas_pct) %>% as.numeric()
s9_ramas  <- cov %>% filter(componente == "TOTAL_SERVICIO") %>% pull(cobertura_ramas_pct) %>% as.numeric()

# S10: tasa de aprobacion funcional
fcm <- datos$functional_correctness_matrix
s10_total <- nrow(fcm)
s10_aprobados <- sum(fcm$aprobado == "SI")
s10_pct <- round(s10_aprobados / s10_total * 100, 1)

# S11: robustez (casos estables sin crash)
# Excluye la fila separadora en blanco y la fila RESUMEN al final del archivo.
rob <- datos$robustness_test_matrix %>%
  filter(!is.na(caso_id), caso_id != "", !grepl("^RESUMEN", caso_id))
s11_total <- nrow(rob)
s11_estables <- sum(rob$estable_sin_crash == "SI", na.rm = TRUE)
s11_pct <- round(s11_estables / s11_total * 100, 1)

# S12: trazabilidad
tm <- datos$traceability_matrix
s12_total <- nrow(tm)
s12_completa <- sum(tm$completitud == "Completa")
s12_pct_completa <- round(s12_completa / s12_total * 100, 1)

# S13: conformidad de API
# cumple puede ser "SI" o "SI (dentro del alcance probado)" -- se cuenta como
# cumplido cualquier valor que EMPIECE con SI (grepl con ancla ^), nunca "NO".
api <- datos$api_response_quality_review %>% filter(!grepl("^RESUMEN", id_hallazgo))
s13_total <- nrow(api)
s13_cumple <- sum(grepl("^SI", api$cumple))
s13_pct <- round(s13_cumple / s13_total * 100, 1)

metrics_S1_S14 <- data.frame(
  variable = c("S1","S2","S3","S3","S5","S6","S7","S8","S9","S9","S10","S11","S12","S13"),
  metrica  = c("code_smells_per_kloc","debt_minutes_per_kloc","complexity_avg","complexity_max",
               "duplicated_lines_percent","bugs_per_kloc","vulnerabilidades_altas_criticas",
               "alertas_zap_altas_medias","cobertura_lineas_pct","cobertura_ramas_pct",
               "tasa_aprobacion_pct","robustez_pct","trazabilidad_completa_pct","conformidad_api_pct"),
  valor = c(get_norm("code_smells_per_kloc"), get_norm("debt_minutes_per_kloc"), s3_avg, s3_max,
            get_norm("duplicated_lines_percent"), get_norm("bugs_per_kloc"), s7_altas_criticas,
            s8_altas, s9_lineas, s9_ramas, s10_pct, s11_pct, s12_pct_completa, s13_pct)
)

out_path <- file.path(OUTPUT_DIR, "metrics_S1_S14.csv")
write.csv(metrics_S1_S14, out_path, row.names = FALSE)
message("[04_calcular_metricas_S1_S14] Escrito: ", out_path)
print(metrics_S1_S14)
