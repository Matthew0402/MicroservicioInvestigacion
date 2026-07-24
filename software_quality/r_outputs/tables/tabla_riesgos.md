## Matriz de riesgos priorizada

|id_riesgo |componente                                                                                                  |severidad         |prioridad |estado                               |
|:---------|:-----------------------------------------------------------------------------------------------------------|:-----------------|:---------|:------------------------------------|
|RISK-01   |shared/include/PostgRestClient.hpp;family-record-service/src/infrastructure/FichaFamiliarRepositoryImpl.cpp |MEDIA             |ALTA      |ABIERTO                              |
|RISK-02   |family-record-service/src/infrastructure/ExceptionHandler.hpp;shared/include/PostgRestClient.hpp            |MEDIA             |ALTA      |ABIERTO                              |
|RISK-03   |shared/include/AmqpConnection.hpp                                                                           |MEDIA             |MEDIA     |ABIERTO_DOCUMENTADO_POR_EL_EQUIPO    |
|RISK-04   |family-record-service/src/infrastructure/ExceptionHandler.hpp                                               |MEDIA             |MEDIA     |ABIERTO                              |
|RISK-05   |family-record-service/src/infrastructure/FichaFamiliarController.hpp                                        |BAJA              |BAJA      |ABIERTO                              |
|RISK-06   |family-record-service/src/infrastructure/FichaFamiliarController.hpp                                        |BAJA              |BAJA      |ABIERTO                              |
|RISK-07   |shared/include/HttpHelpers.hpp                                                                              |BAJA              |BAJA      |ABIERTO                              |
|RISK-08   |family-record-service/src/infrastructure/TelemetryService.cpp (lineas 375-448)                              |BAJA              |BAJA      |ABIERTO                              |
|RISK-09   |family-record-service/src/infrastructure/TelemetryService.cpp;.hpp                                          |BAJA              |BAJA      |ABIERTO                              |
|RISK-10   |schema.sql (infraestructura compartida, fuera del codigo propio de family-record-service)                   |BAJA (contextual) |MEDIA     |FUERA_DE_ALCANCE_DIRECTO_DOCUMENTADO |
|RISK-11   |transversal                                                                                                 |BAJA              |BAJA      |ABIERTO                              |
