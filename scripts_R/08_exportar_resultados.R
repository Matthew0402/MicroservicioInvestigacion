# 08_exportar_resultados.R
# Proposito: dejar un manifiesto final de todos los productos generados por el
#            pipeline, con nombres estables, listos para el informe LaTeX.
# Entrada:  contenido de software_quality/r_outputs/ (tablas, figuras, CSV)
# Salida:   software_quality/r_outputs/MANIFEST_R.csv

if (!exists("software_quality_summary_R")) source("07_generar_figuras.R")
source("config.R", local = FALSE)

archivos_generados <- list.files(OUTPUT_DIR, recursive = TRUE, full.names = FALSE)

manifest <- data.frame(
  archivo = archivos_generados,
  ruta_completa = file.path("software_quality", "r_outputs", archivos_generados),
  tamano_bytes = file.info(file.path(OUTPUT_DIR, archivos_generados))$size,
  generado_en = as.character(Sys.time())
)

out_path <- file.path(OUTPUT_DIR, "MANIFEST_R.csv")
write.csv(manifest, out_path, row.names = FALSE)

message("[08_exportar_resultados] ", nrow(manifest), " archivos exportados. Manifiesto: ", out_path)
message("[08_exportar_resultados] Pipeline scripts_R completado exitosamente para ",
        MICROSERVICIO, " @ ", COMMIT_HASH)
print(manifest)
