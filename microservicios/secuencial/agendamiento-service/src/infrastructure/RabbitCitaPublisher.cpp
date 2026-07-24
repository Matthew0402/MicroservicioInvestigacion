#include "infrastructure/RabbitCitaPublisher.hpp"
#include "infrastructure/RabbitConfig.hpp"
#include "infrastructure/CitaMapper.hpp"

RabbitCitaPublisher::RabbitCitaPublisher(std::shared_ptr<AmqpConnection> amqp)
    : amqp_(std::move(amqp)) {
    amqp_->declareExchange(RabbitConfig::EXCHANGE);
}

void RabbitCitaPublisher::publicar(const Cita& cita, const std::string& evento) {
    // Routing key: "citas.cita-agendada", "citas.cita-anulada", etc.
    std::string routingKey = std::string("citas.") + evento;

    nlohmann::json payload = CitaMapper::toJson(cita);
    payload["id_cita"] = cita.id;
    payload["evento"]  = evento;

    amqp_->publish(RabbitConfig::EXCHANGE, routingKey, payload.dump());
}
