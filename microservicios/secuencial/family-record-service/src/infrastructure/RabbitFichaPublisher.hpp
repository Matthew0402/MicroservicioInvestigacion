#pragma once
#include <memory>
#include "domain/FichaEventPublisher.hpp"
#include "AmqpConnection.hpp"

// ─── Adaptador de salida: publica eventos de ficha en RabbitMQ ───────────────
class RabbitFichaPublisher : public FichaEventPublisher {
public:
    explicit RabbitFichaPublisher(std::shared_ptr<AmqpConnection> amqp);

    void publicar(const FichaFamiliar& ficha, const std::string& evento) override;

private:
    std::shared_ptr<AmqpConnection> amqp_;
};
