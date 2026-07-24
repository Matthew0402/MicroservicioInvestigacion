# 03_limpiar_y_normalizar.R
# Proposito: aplicar las reglas de inclusion/exclusion y normalizacion por KLOC
#            documentadas en la seccion 10 de CLAUDE.md, RECALCULANDO de forma
#            independiente las metricas normalizadas a partir de los datos
#            crudos (no se copian los valores ya calculados manualmente; esto
#            sirve como verificacion cruzada de reproducibilidad).
# Entrada:  datos$source_code_inventory, datos$static_analysis_findings_detail,
#           datos$duplication_report
# Salida:   objeto `analitico` en memoria + software_quality/r_outputs/kloc_normalizado_R.csv

suppressPackageStartupMessages(library(dplyr))

if (!exists("datos")) source("02_validar_estructura.R")
source("config.R", local = FALSE)

# --- Regla de calculo: LOC base = codigo de produccion EXCLUSIVO del servicio ---
inv <- datos$source_code_inventory
loc_src <- inv %>%
  filter(categoria == "propio", incluido_en_analisis == "SI") %>%
  summarise(loc = sum(as.numeric(loc), na.rm = TRUE)) %>%
  pull(loc)

loc_compartido <- inv %>%
  filter(categoria == "compartido") %>%
  summarise(loc = sum(as.numeric(loc), na.rm = TRUE)) %>%
  pull(loc)

loc_total_analisis_duplicacion <- loc_src + loc_compartido

stopifnot(loc_src > 0)  # Regla: no calcular densidades cuando LOC = 0

# --- Recalculo independiente de S1/S2/S6 a partir del detalle de hallazgos ---
det <- datos$static_analysis_findings_detail %>%
  filter(clasificacion_S %in% c("S1", "S6"))

code_smells_recalc <- det %>% filter(clasificacion_S == "S1") %>% summarise(n = sum(conteo)) %>% pull(n)
bugs_recalc        <- det %>% filter(clasificacion_S == "S6") %>% summarise(n = sum(conteo)) %>% pull(n)
debt_min_recalc     <- det %>% summarise(m = sum(minutos_total)) %>% pull(m)

kloc_normalizado_R <- data.frame(
  metrica = c("code_smells_per_kloc", "bugs_per_kloc", "debt_minutes_per_kloc"),
  valor_absoluto = c(code_smells_recalc, bugs_recalc, debt_min_recalc),
  loc_base = loc_src,
  valor_normalizado_kloc = round(c(code_smells_recalc, bugs_recalc, debt_min_recalc) / (loc_src / 1000), 2)
)

# --- Recalculo independiente de S5 (duplicacion) ---
dup <- datos$duplication_report
dup_lineas <- dup %>% filter(metrica == "duplicated_lines") %>% pull(valor) %>% as.numeric()
dup_loc    <- dup %>% filter(metrica == "loc_analizado") %>% pull(valor) %>% as.numeric()
dup_pct_recalc <- round(dup_lineas / dup_loc * 100, 2)

kloc_normalizado_R <- rbind(kloc_normalizado_R, data.frame(
  metrica = "duplicated_lines_percent",
  valor_absoluto = dup_lineas,
  loc_base = dup_loc,
  valor_normalizado_kloc = dup_pct_recalc
))

# Objeto analitico consolidado para los scripts siguientes
analitico <- list(
  loc_src = loc_src,
  loc_compartido = loc_compartido,
  loc_total_duplicacion = loc_total_analisis_duplicacion,
  kloc_normalizado = kloc_normalizado_R
)

out_path <- file.path(OUTPUT_DIR, "kloc_normalizado_R.csv")
write.csv(kloc_normalizado_R, out_path, row.names = FALSE)
message("[03_limpiar_y_normalizar] loc_src=", loc_src, " loc_compartido=", loc_compartido)
message("[03_limpiar_y_normalizar] Verificacion cruzada de KLOC escrita en: ", out_path)
print(kloc_normalizado_R)
