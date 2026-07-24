## Correctitud funcional (S10) por caso de prueba

|caso_id |endpoint              |metodo |tipo_caso          |aprobado |
|:-------|:---------------------|:------|:------------------|:--------|
|TC-01   |/health               |GET    |valido             |SI       |
|TC-02   |/fichas               |POST   |valido             |SI       |
|TC-03   |/fichas               |POST   |valido-idempotente |SI       |
|TC-04   |/fichas               |POST   |invalido           |SI       |
|TC-05   |/fichas               |POST   |invalido           |SI       |
|TC-06   |/fichas               |POST   |invalido           |SI       |
|TC-07   |/fichas               |POST   |invalido           |SI       |
|TC-08   |/fichas               |POST   |invalido           |SI       |
|TC-09   |/fichas               |POST   |limite             |SI       |
|TC-10   |/fichas               |GET    |valido             |SI       |
|TC-11   |/fichas?numero_ficha= |GET    |valido             |SI       |
|TC-12   |/fichas?numero_ficha= |GET    |invalido           |SI       |
|TC-13   |/fichas/:id           |GET    |valido             |SI       |
|TC-14   |/fichas/:id           |GET    |invalido           |SI       |
|TC-15   |/fichas/:id           |GET    |invalido           |SI       |
|TC-16   |/fichas/:id           |PATCH  |valido             |SI       |
|TC-17   |/fichas/:id           |PATCH  |invalido           |SI       |
|TC-18   |/fichas/:id           |PATCH  |invalido           |SI       |
|TC-19   |/telemetry/status     |GET    |valido             |SI       |
|TC-20   |/fichas/:id           |DELETE |valido             |SI       |
|TC-21   |/fichas/:id           |DELETE |invalido           |SI       |
|TC-22   |/fichas/:id           |DELETE |invalido           |SI       |
|TC-23   |/fichas?numero_ficha= |GET    |seguridad          |SI       |
|TC-24   |/fichas               |POST   |seguridad          |SI       |
