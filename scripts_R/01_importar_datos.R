# 01_importar_datos.R
# Proposito: leer los CSV/JSON fuente generados por las herramientas SIN modificarlos.
# Entrada:  archivos originales en software_quality/*.csv y software_quality/*.json
# Salida:   lista `datos` con un data.frame o lista por archivo (objeto en memoria,
#           reutilizado por los scripts siguientes via source()).

suppressPackageStartupMessages({
  library(readr)
  library(jsonlite)
})

source("config.R", local = FALSE)

leer_csv_seguro <- function(nombre_archivo) {
  ruta <- file.path(SQ_DIR, nombre_archivo)
  if (!file.exists(ruta)) {
    warning("[01_importar_datos] No existe: ", ruta)
    return(NULL)
  }
  readr::read_csv(ruta, show_col_types = FALSE, progress = FALSE)
}

datos <- list(
  software_meta                    = jsonlite::fromJSON(file.path(SQ_DIR, "software_meta.json")),
  quality_gate_rules                = jsonlite::fromJSON(file.path(SQ_DIR, "quality_gate_rules.json")),
  source_code_inventory             = leer_csv_seguro("source_code_inventory.csv"),
  static_quality_summary            = leer_csv_seguro("static_quality_summary.csv"),
  complexity_report                 = leer_csv_seguro("complexity_report.csv"),
  duplication_report                = leer_csv_seguro("duplication_report.csv"),
  static_security_report            = leer_csv_seguro("static_security_report.csv"),
  dynamic_security_zap_report       = leer_csv_seguro("dynamic_security_zap_report.csv"),
  coverage_report                   = leer_csv_seguro("coverage_report.csv"),
  functional_correctness_matrix     = leer_csv_seguro("functional_correctness_matrix.csv"),
  robustness_test_matrix            = leer_csv_seguro("robustness_test_matrix.csv"),
  traceability_matrix               = leer_csv_seguro("traceability_matrix.csv"),
  api_response_quality_review       = leer_csv_seguro("api_response_quality_review.csv"),
  architecture_quality_review       = leer_csv_seguro("architecture_quality_review.csv"),
  memory_safety_report              = leer_csv_seguro("memory_safety_report.csv"),
  c_cpp_boundary_review             = leer_csv_seguro("c_cpp_boundary_review.csv"),
  software_quality_summary          = leer_csv_seguro("software_quality_summary.csv"),
  software_quality_gate             = leer_csv_seguro("software_quality_gate.csv"),
  software_risk_matrix              = leer_csv_seguro("software_risk_matrix.csv"),
  data_dictionary_software          = leer_csv_seguro("data_dictionary_software.csv"),
  static_analysis_findings_detail   = leer_csv_seguro("evidence/static_analysis_findings_detail.csv")
)

n_importados <- sum(!vapply(datos, is.null, logical(1)))
message("[01_importar_datos] Objetos importados: ", n_importados, " / ", length(datos))
