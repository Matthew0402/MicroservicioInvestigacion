## Conformidad arquitectonica (A1)

|criterio                                      |frontera                   |cumple         |
|:---------------------------------------------|:--------------------------|:--------------|
|Dominio no depende de HTTP/BD/framework       |domain                     |SI             |
|Aplicacion define casos de uso y puertos      |application                |SI             |
|Infraestructura implementa los puertos        |infrastructure             |SI             |
|Dependencias apuntan hacia el nucleo          |transversal                |SI             |
|Contratos de entrada/salida explicitos        |transversal                |SI             |
|Errores controlados sin exposicion sensible   |infrastructure             |PARCIAL        |
|Pruebas asociadas a casos de uso              |application                |SI             |
|Pruebas asociadas a endpoints                 |infrastructure             |SI             |
|Fallo de escritura no silencioso en DELETE    |application+infrastructure |SI (corregido) |
|Idempotencia documentada y verificada         |application                |SI             |
|Publicacion de eventos: fiabilidad de entrega |infrastructure             |PARCIAL        |
