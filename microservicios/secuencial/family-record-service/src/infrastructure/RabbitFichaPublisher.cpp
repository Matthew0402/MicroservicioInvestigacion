#include "infrastructure/RabbitFichaPublisher.hpp"
#include "infrastructure/RabbitConfig.hpp"
#include "json.hpp"

RabbitFichaPublisher::RabbitFichaPublisher(std::shared_ptr<AmqpConnection> amqp)
    : amqp_(std::move(amqp)) {
    // Declarar la cola durable al iniciar (idempotente)
    amqp_->declareQueue(RabbitConfig::QUEUE);
}

// ─── Publicar evento en fichas.queue ─────────────────────────────────────────
// Publica directamente a la cola (exchange vacío = default exchange de AMQP).
// El routing key es el nombre de la cola en el default exchange.
void RabbitFichaPublisher::publicar(const FichaFamiliar& ficha,
                                     const std::string& evento) {
    nlohmann::json payload = {
        {"id",             ficha.id},
        {"numero_ficha",   ficha.numeroFicha},
        {"nombre_familia", ficha.nombreFamilia},
        {"jefe_hogar",     ficha.jefeHogar},
        {"direccion",      ficha.direccion},
        {"fecha_creacion", ficha.fechaCreacion},
        {"evento",         evento}
    };

    // "" = default exchange; routing key = nombre de la cola
    amqp_->publish("", RabbitConfig::QUEUE, payload.dump());
}
