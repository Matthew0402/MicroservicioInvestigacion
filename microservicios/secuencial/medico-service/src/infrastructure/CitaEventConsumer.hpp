#pragma once
#include <memory>
#include "application/MedicoService.hpp"
#include "AmqpConnection.hpp"

// Corre en un std::thread dedicado — consume citas.cita-agendada de RabbitMQ
class CitaEventConsumer {
public:
    CitaEventConsumer(std::shared_ptr<AmqpConnection> amqp,
                      std::shared_ptr<MedicoService>  service);

    void start(); // bloqueante
private:
    std::shared_ptr<AmqpConnection> amqp_;
    std::shared_ptr<MedicoService>  service_;
};
