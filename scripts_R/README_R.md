# scripts_R — Pipeline reproducible de importación, validación y consolidación

Microservicio evaluado: **family-record-service** (commit `09a7f54033f4f71ae8dc7a70707d8f8a93226893`, rama `master`, repo local `microservicios/secuencial`).

## Requisitos

- R >= 4.4 (probado con la imagen Docker `rocker/tidyverse:4.4.1`, que ya incluye
  `dplyr`, `readr`, `tidyr`, `ggplot2`, `stringr`, `knitr`).
- Paquete adicional: `jsonlite` (se instala automáticamente si falta).
- No requiere instalación local de R: todo el pipeline se ejecutó y se documenta
  vía Docker para garantizar reproducibilidad exacta del entorno.

## Cómo reproducir (Docker, recomendado)

Desde la raíz del proyecto (`MicroservicioInvestigacion/`):

```bash
docker run --rm -v "$(pwd)":/proj -w /proj/scripts_R rocker/tidyverse:4.4.1 bash -c '
  Rscript -e "install.packages(\"jsonlite\", repos=\"https://cloud.r-project.org\")"
  Rscript run_all.R
'
```

## Cómo reproducir (R local)

```r
setwd("scripts_R")
install.packages(c("dplyr","readr","jsonlite","ggplot2","knitr"))
source("run_all.R")
```

## Orden de ejecución (también disponible como `run_all.R`)

| Script | Propósito | Entrada | Salida |
| :--- | :--- | :--- | :--- |
| `config.R` | Rutas y constantes (umbrales del quality gate, colores). | — | Variables de entorno de sesión |
| `01_importar_datos.R` | Lee todos los CSV/JSON fuente de `software_quality/` sin modificarlos. | CSV/JSON originales | objeto `datos` (lista en memoria) |
| `02_validar_estructura.R` | Verifica filas/columnas/NA/duplicados de cada archivo importado. | `datos` | `r_outputs/validation_report_R.csv` |
| `03_limpiar_y_normalizar.R` | Recalcula de forma independiente los KLOC y las métricas normalizadas (S1/S2/S5/S6) como verificación cruzada. | `datos` | `r_outputs/kloc_normalizado_R.csv` + objeto `analitico` |
| `04_calcular_metricas_S1_S14.R` | Calcula el valor representativo de cada variable S1–S14. | `datos`, `analitico` | `r_outputs/metrics_S1_S14.csv` |
| `05_consolidar_microservicios.R` | Consolida en un resumen único (microservicio, commit, métricas), sin mezclar versiones. | `metrics_S1_S14` | `r_outputs/software_quality_summary_R.csv` |
| `06_generar_tablas.R` | Genera tablas en Markdown para el informe. | `datos`, `software_quality_summary_R` | `r_outputs/tables/*.md` |
| `07_generar_figuras.R` | Genera las figuras de la sección 14.2 de CLAUDE.md (ggplot2). | `datos`, `metrics_S1_S14`, `analitico` | `r_outputs/figures/*.png` |
| `08_exportar_resultados.R` | Genera el manifiesto final de todos los productos. | `r_outputs/` | `r_outputs/MANIFEST_R.csv` |

## Entradas (no se modifican)

Todos los archivos `software_quality/*.csv`, `software_quality/*.json` y
`software_quality/evidence/static_analysis_findings_detail.csv` generados en las
fases 0–7 de la evaluación (build real, análisis estático real, cobertura real,
pruebas funcionales reales, escaneo dinámico real, sanitizers reales).

## Salidas

Todo se escribe en `software_quality/r_outputs/`:

- `validation_report_R.csv` — validación estructural de cada archivo fuente.
- `kloc_normalizado_R.csv` — recálculo independiente de S1/S2/S5/S6 por KLOC.
- `metrics_S1_S14.csv` — valor representativo de cada variable S1–S14.
- `software_quality_summary_R.csv` — consolidado final (microservicio + commit + métricas).
- `MANIFEST_R.csv` — listado de todos los archivos generados por el pipeline.
- `tables/*.md` — 7 tablas en Markdown.
- `figures/*.png` — 8 figuras (cobertura, correctitud funcional, hallazgos por KLOC,
  complejidad, duplicación, SAST/DAST, trazabilidad/API/errores, arquitectura/ABI).

## Principios de diseño

- No se usan datos ilustrativos en ningún punto: todo se lee de los CSV/JSON
  reales producidos por las herramientas (clang-tidy, cppcheck, lizard, PMD-CPD,
  gcov/lcov, Postman/Newman, OWASP ZAP, ASan/UBSan).
- `03_limpiar_y_normalizar.R` **recalcula** las métricas normalizadas a partir de
  los datos crudos en vez de copiar los valores ya presentes en los CSV, como
  verificación cruzada de reproducibilidad (si algún valor no coincidiera con el
  documentado manualmente en `software_quality/*.csv`, seria una señal de alerta
  a investigar).
- No se mezcla family-record-service con los otros 3 microservicios del monorepo
  (`agendamiento-service`, `pacientes-service`, `medico-service`) ni con la
  versión paralela (OpenMP) del mismo servicio — quedan fuera del alcance de esta
  evaluación (sección 5 de `CLAUDE.md`).

## Registro de sesión

`sessionInfo_R.txt` (generado automáticamente por `run_all.R` al final de la
ejecución) documenta la versión exacta de R y de cada paquete utilizado.
