# 02_validar_estructura.R
# Proposito: comprobar columnas, tipos, valores faltantes y duplicados en los
#            data.frame importados por 01_importar_datos.R.
# Entrada:  objeto `datos` (creado por 01_importar_datos.R; este script asume
#           que ya fue sourced en la misma sesion, ver 08_exportar_resultados.R
#           o ejecutar en orden con --vanilla via el mismo proceso Rscript).
# Salida:   software_quality/r_outputs/validation_report_R.csv

suppressPackageStartupMessages(library(dplyr))

if (!exists("datos")) source("01_importar_datos.R")
source("config.R", local = FALSE)

validar_df <- function(nombre, df) {
  if (is.null(df)) {
    return(data.frame(
      archivo = nombre, filas = NA, columnas = NA,
      columnas_con_NA = NA, filas_duplicadas = NA,
      estado = "NO_IMPORTADO", observacion = "Archivo ausente o con error de lectura"
    ))
  }
  if (!is.data.frame(df)) {
    return(data.frame(
      archivo = nombre, filas = NA, columnas = NA,
      columnas_con_NA = NA, filas_duplicadas = NA,
      estado = "NO_APLICA", observacion = "Objeto JSON no tabular (software_meta/quality_gate_rules)"
    ))
  }
  n_dup <- sum(duplicated(df))
  cols_na <- sum(vapply(df, function(col) any(is.na(col)), logical(1)))
  data.frame(
    archivo = nombre,
    filas = nrow(df),
    columnas = ncol(df),
    columnas_con_NA = cols_na,
    filas_duplicadas = n_dup,
    estado = if (n_dup > 0) "OK_CON_DUPLICADOS" else "OK",
    observacion = if (n_dup > 0) paste(n_dup, "fila(s) duplicada(s) detectada(s)") else "Sin problemas estructurales"
  )
}

validation_report_R <- do.call(rbind, lapply(names(datos), function(n) validar_df(n, datos[[n]])))

out_path <- file.path(OUTPUT_DIR, "validation_report_R.csv")
write.csv(validation_report_R, out_path, row.names = FALSE)
message("[02_validar_estructura] Reporte de validacion escrito en: ", out_path)
print(validation_report_R)
