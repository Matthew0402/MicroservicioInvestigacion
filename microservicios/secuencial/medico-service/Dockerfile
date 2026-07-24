FROM ubuntu:22.04 AS builder

RUN apt-get update && apt-get install -y \
    cmake ninja-build g++ \
    librabbitmq-dev libssl-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY vendor/httplib.h  vendor/httplib.h
COPY vendor/json.hpp   vendor/json.hpp
COPY shared/           shared/
COPY agendamiento-service/ agendamiento-service/
COPY pacientes-service/ pacientes-service/
COPY medico-service/   medico-service/
COPY CMakeLists.txt    CMakeLists.txt

RUN cmake -B build -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DUSE_SYSTEM_RABBITMQ=ON \
    && cmake --build build --target medico-service

FROM ubuntu:22.04
RUN apt-get update && apt-get install -y librabbitmq4 && rm -rf /var/lib/apt/lists/*
COPY --from=builder /app/build/medico-service/medico-service /usr/local/bin/medico-service
EXPOSE 8083
CMD ["medico-service"]
