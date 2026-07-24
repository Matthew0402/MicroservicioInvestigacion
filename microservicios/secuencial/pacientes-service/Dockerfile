FROM ubuntu:22.04 AS builder

RUN apt-get update && apt-get install -y \
    cmake ninja-build g++ \
    librabbitmq-dev libssl-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY vendor/httplib.h   vendor/httplib.h
COPY vendor/json.hpp    vendor/json.hpp
COPY shared/            shared/
COPY agendamiento-service/ agendamiento-service/
COPY pacientes-service/ pacientes-service/
COPY medico-service/    medico-service/
COPY CMakeLists.txt     CMakeLists.txt

RUN cmake -B build -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DUSE_SYSTEM_RABBITMQ=ON \
    && cmake --build build --target pacientes-service

FROM ubuntu:22.04
RUN apt-get update && apt-get install -y librabbitmq4 && rm -rf /var/lib/apt/lists/*
COPY --from=builder /app/build/pacientes-service/pacientes-service /usr/local/bin/pacientes-service
EXPOSE 8082
CMD ["pacientes-service"]
