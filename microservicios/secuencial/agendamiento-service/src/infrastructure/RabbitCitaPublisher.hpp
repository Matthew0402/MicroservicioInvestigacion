#pragma once
#include <memory>
#include "domain/CitaEventPublisher.hpp"
#include "AmqpConnection.hpp"

class RabbitCitaPublisher : public CitaEventPublisher {
public:
    explicit RabbitCitaPublisher(std::shared_ptr<AmqpConnection> amqp);
    void publicar(const Cita& cita, const std::string& evento) override;

private:
    std::shared_ptr<AmqpConnection> amqp_;
};
