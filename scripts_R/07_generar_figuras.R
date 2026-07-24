# 07_generar_figuras.R
# Proposito: generar las figuras reproducibles de resultados reales (ggplot2)
#            requeridas en la seccion 14.2 de CLAUDE.md.
# Entrada:  `datos`, `software_quality_summary_R`, `metrics_S1_S14`
# Salida:   software_quality/r_outputs/figures/*.png

suppressPackageStartupMessages({
  library(ggplot2)
  library(dplyr)
})

if (!exists("software_quality_summary_R")) source("06_generar_tablas.R")
source("config.R", local = FALSE)

tema_base <- theme_minimal(base_size = 12) +
  theme(plot.title = element_text(face = "bold"), legend.position = "bottom")

guardar <- function(p, nombre, w = 8, h = 5) {
  ruta <- file.path(FIGURES_DIR, nombre)
  ggsave(ruta, p, width = w, height = h, dpi = 150)
  message("[07_generar_figuras] Figura escrita: ", ruta)
}

# --- Figura 1: Cobertura de lineas por componente ---
cov_fig <- datos$coverage_report %>%
  filter(!componente %in% c("TOTAL_SERVICIO", "TOTAL_APLICACION_DOMINIO_UNITARIA")) %>%
  mutate(archivo_corto = basename(archivo))

p1 <- ggplot(cov_fig, aes(x = reorder(archivo_corto, cobertura_lineas_pct), y = cobertura_lineas_pct, fill = componente)) +
  geom_col() +
  geom_hline(yintercept = UMBRAL_S9_ACEPTABLE, linetype = "dashed", color = COLOR_CRITICO) +
  coord_flip() +
  labs(title = "S9 — Cobertura de lineas por archivo", subtitle = "family-record-service (linea punteada = umbral aceptable 70%)",
       x = NULL, y = "% lineas cubiertas") +
  tema_base
guardar(p1, "fig01_cobertura_lineas.png", h = 6)

# --- Figura 2: Tasa de aprobacion funcional (S10) ---
s10_df <- datos$functional_correctness_matrix %>% count(aprobado)
p2 <- ggplot(s10_df, aes(x = aprobado, y = n, fill = aprobado)) +
  geom_col() +
  geom_text(aes(label = n), vjust = -0.4) +
  scale_fill_manual(values = c("SI" = COLOR_ACEPTABLE, "NO" = COLOR_CRITICO)) +
  labs(title = "S10 — Correctitud funcional", subtitle = paste0(sum(s10_df$n[s10_df$aprobado=="SI"]), " de ", sum(s10_df$n), " casos aprobados"),
       x = "Resultado", y = "Numero de casos") +
  tema_base
guardar(p2, "fig02_correctitud_funcional.png")

# --- Figura 3: Code smells / deuda / bugs / vulnerabilidades normalizados por KLOC ---
kloc_fig <- analitico$kloc_normalizado %>%
  filter(metrica %in% c("code_smells_per_kloc", "bugs_per_kloc"))
p3 <- ggplot(kloc_fig, aes(x = metrica, y = valor_normalizado_kloc, fill = metrica)) +
  geom_col() +
  geom_text(aes(label = valor_normalizado_kloc), vjust = -0.4) +
  scale_fill_manual(values = c("code_smells_per_kloc" = COLOR_NEUTRO, "bugs_per_kloc" = COLOR_WARNING)) +
  labs(title = "S1/S6 — Hallazgos estaticos normalizados por KLOC",
       subtitle = paste0("LOC base (src exclusivo) = ", analitico$loc_src),
       x = NULL, y = "Hallazgos / KLOC") +
  tema_base + theme(legend.position = "none")
guardar(p3, "fig03_smells_bugs_por_kloc.png")

# --- Figura 4: Complejidad ciclomatica (todas las funciones propias) + duplicacion ---
comp_fig <- datos$complexity_report %>% filter(categoria == "propio")
p4a <- ggplot(comp_fig, aes(x = as.numeric(complejidad_ciclomatica))) +
  geom_histogram(binwidth = 1, fill = COLOR_NEUTRO, color = "white") +
  geom_vline(xintercept = UMBRAL_S3_ACEPTABLE, linetype = "dashed", color = COLOR_WARNING) +
  geom_vline(xintercept = UMBRAL_S3_WARNING_MAX, linetype = "dashed", color = COLOR_CRITICO) +
  labs(title = "S3 — Distribucion de complejidad ciclomatica (52 funciones, src/)",
       subtitle = "Lineas punteadas: umbral aceptable (15) y critico (30)",
       x = "CCN", y = "Numero de funciones") +
  tema_base
guardar(p4a, "fig04a_complejidad_ciclomatica.png")

dup_pct <- analitico$kloc_normalizado %>% filter(metrica == "duplicated_lines_percent") %>% pull(valor_normalizado_kloc)
p4b <- ggplot(data.frame(x = "family-record-service", pct = dup_pct), aes(x = x, y = pct)) +
  geom_col(fill = COLOR_ACEPTABLE, width = 0.4) +
  geom_hline(yintercept = UMBRAL_S5_ACEPTABLE, linetype = "dashed", color = COLOR_WARNING) +
  geom_hline(yintercept = UMBRAL_S5_WARNING_MAX, linetype = "dashed", color = COLOR_CRITICO) +
  ylim(0, 25) +
  labs(title = "S5 — Duplicacion de codigo", subtitle = "Lineas punteadas: umbral aceptable (10%) y critico (20%)",
       x = NULL, y = "% lineas duplicadas") +
  tema_base
guardar(p4b, "fig04b_duplicacion.png", w = 5)

# --- Figura 5: Hallazgos SAST y DAST por severidad ---
sast <- datos$static_security_report %>%
  filter(!is.na(id), !grepl("^RESUMEN", id)) %>%
  mutate(origen = "SAST", severidad_simple = gsub("\\s*\\(.*\\)", "", severidad)) %>%
  count(origen, severidad_simple)

dast <- datos$dynamic_security_zap_report %>%
  filter(!is.na(alerta), !grepl("^RESUMEN", alerta)) %>%
  mutate(origen = "DAST") %>%
  group_by(origen, severidad_simple = riesgo) %>%
  summarise(n = sum(as.numeric(conteo_instancias), na.rm = TRUE), .groups = "drop")

sast_dast <- bind_rows(sast, dast)
p5 <- ggplot(sast_dast, aes(x = severidad_simple, y = n, fill = origen)) +
  geom_col(position = "dodge") +
  labs(title = "S7/S8 — Hallazgos estaticos (SAST) y dinamicos (DAST) por severidad",
       x = "Severidad", y = "Numero de hallazgos", fill = "Origen") +
  tema_base
guardar(p5, "fig05_sast_dast.png")

# --- Figura 6: Trazabilidad, conformidad de API y manejo de errores ---
s12_pct <- metrics_S1_S14 %>% filter(metrica == "trazabilidad_completa_pct") %>% pull(valor)
s13_pct <- metrics_S1_S14 %>% filter(metrica == "conformidad_api_pct") %>% pull(valor)
s14_pct <- datos$robustness_test_matrix %>%
  filter(!is.na(caso_id), caso_id != "", !grepl("^RESUMEN", caso_id)) %>%
  summarise(pct = round(sum(grepl("^SI", codigo_correcto), na.rm = TRUE) / n() * 100, 1)) %>% pull(pct)

resumen_s12_13_14 <- data.frame(
  variable = c("S12 Trazabilidad completa", "S13 Conformidad API", "S14 Manejo de errores correcto"),
  pct = c(s12_pct, s13_pct, s14_pct)
)
p6 <- ggplot(resumen_s12_13_14, aes(x = variable, y = pct, fill = variable)) +
  geom_col() +
  geom_text(aes(label = paste0(pct, "%")), vjust = -0.4) +
  ylim(0, 100) +
  labs(title = "S12/S13/S14 — Trazabilidad, conformidad de API y manejo de errores",
       x = NULL, y = "%") +
  tema_base + theme(legend.position = "none", axis.text.x = element_text(angle = 20, hjust = 1))
guardar(p6, "fig06_trazabilidad_api_errores.png")

# --- Figura 7: Conformidad arquitectonica (A1) y hallazgos de memoria/ABI (A2) ---
a1_df <- datos$architecture_quality_review %>% count(cumple)
p7a <- ggplot(a1_df, aes(x = cumple, y = n, fill = cumple)) +
  geom_col() +
  geom_text(aes(label = n), vjust = -0.4) +
  scale_fill_manual(values = c("SI" = COLOR_ACEPTABLE, "PARCIAL" = COLOR_WARNING, "NO" = COLOR_CRITICO)) +
  labs(title = "A1 — Conformidad arquitectonica por criterio", x = "Cumple", y = "Numero de criterios") +
  tema_base + theme(legend.position = "none")
guardar(p7a, "fig07a_arquitectura.png", w = 6)

abi_df <- datos$c_cpp_boundary_review %>% filter(!is.na(id)) %>% count(estado)
p7b <- ggplot(abi_df, aes(x = reorder(estado, n), y = n)) +
  geom_col(fill = COLOR_NEUTRO) +
  geom_text(aes(label = n), hjust = -0.2) +
  coord_flip() +
  labs(title = "A2 — Hallazgos en la frontera C/C++ (rabbitmq-c)", x = NULL, y = "Numero de hallazgos") +
  tema_base
guardar(p7b, "fig07b_frontera_c_cpp.png", w = 9, h = 5)

message("[07_generar_figuras] Total figuras generadas: ", length(list.files(FIGURES_DIR, pattern = "\\.png$")))
