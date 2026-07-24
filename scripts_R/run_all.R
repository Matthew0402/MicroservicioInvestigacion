# run_all.R
# Ejecuta el pipeline completo en orden (01 a 08) en una sola sesion de R.
# Uso:  Rscript run_all.R   (ejecutar con working directory = scripts_R/)

scripts <- c(
  "01_importar_datos.R",
  "02_validar_estructura.R",
  "03_limpiar_y_normalizar.R",
  "04_calcular_metricas_S1_S14.R",
  "05_consolidar_microservicios.R",
  "06_generar_tablas.R",
  "07_generar_figuras.R",
  "08_exportar_resultados.R"
)

for (s in scripts) {
  message("\n==================== ", s, " ====================")
  source(s, local = FALSE, echo = FALSE)
}

message("\n[run_all.R] Pipeline completo ejecutado sin errores.")

# Registrar sesionInfo para reproducibilidad (E27)
sink("sessionInfo_R.txt")
cat("Generado por run_all.R el", as.character(Sys.time()), "\n\n")
print(sessionInfo())
sink()
