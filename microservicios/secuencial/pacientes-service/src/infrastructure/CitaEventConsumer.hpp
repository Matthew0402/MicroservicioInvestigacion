#pragma once
#include <memory>
#include "application/PacienteService.hpp"
#include "AmqpConnection.hpp"

// Corre en un std::thread dedicado — consume citas.* de RabbitMQ
class CitaEventConsumer {
public:
    CitaEventConsumer(std::shared_ptr<AmqpConnection>  amqp,
                      std::shared_ptr<PacienteService> service);

    void start(); // bloqueante — llamar desde std::thread
private:
    std::shared_ptr<AmqpConnection>  amqp_;
    std::shared_ptr<PacienteService> service_;
};
