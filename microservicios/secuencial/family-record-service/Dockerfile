FROM ubuntu:22.04 AS builder

RUN apt-get update && apt-get install -y --no-install-recommends \
    cmake ninja-build g++ librabbitmq-dev libssl-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY vendor/httplib.h  vendor/httplib.h
COPY vendor/json.hpp   vendor/json.hpp
COPY shared/           shared/
COPY agendamiento-service/ agendamiento-service/
COPY pacientes-service/    pacientes-service/
COPY medico-service/       medico-service/
COPY family-record-service/ family-record-service/
COPY CMakeLists.txt    CMakeLists.txt

# Sin -DENABLE_OPENMP — versión baseline secuencial pura
RUN cmake -B build -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DUSE_SYSTEM_RABBITMQ=ON \
    && cmake --build build --target family-record-service

FROM ubuntu:22.04
RUN apt-get update && apt-get install -y --no-install-recommends \
    librabbitmq4 wget \
    && rm -rf /var/lib/apt/lists/*

RUN mkdir -p /data/telemetry

COPY --from=builder /app/build/family-record-service/family-record-service \
                    /usr/local/bin/family-record-service

ENV POSTGREST_HOST=postgrest POSTGREST_PORT=3000 \
    RABBIT_HOST=rabbitmq RABBIT_PORT=5672 \
    RABBIT_USER=guest RABBIT_PASS=guest PORT=8084 \
    TELEMETRY_RUN_ID=1 \
    TELEMETRY_OUTPUT_DIR=/data/telemetry \
    TELEMETRY_SCENARIO=family_record_secuencial \
    TELEMETRY_MODE=secuencial \
    TELEMETRY_THREADS=200 \
    TELEMETRY_TOTAL_REQS=10000 \
    TELEMETRY_HW_INTERVAL_MS=1000

EXPOSE 8084
HEALTHCHECK --interval=10s --timeout=3s --start-period=15s --retries=3 \
    CMD wget -qO- http://localhost:8084/health || exit 1
CMD ["family-record-service"]
