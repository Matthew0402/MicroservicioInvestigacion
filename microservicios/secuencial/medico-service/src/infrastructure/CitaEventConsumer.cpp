#include "infrastructure/CitaEventConsumer.hpp"
#include "infrastructure/RabbitConfig.hpp"
#include "json.hpp"
#include <iostream>

CitaEventConsumer::CitaEventConsumer(std::shared_ptr<AmqpConnection> amqp,
                                     std::shared_ptr<MedicoService>  service)
    : amqp_(std::move(amqp)), service_(std::move(service)) {}

void CitaEventConsumer::start() {
    amqp_->declareExchange(RabbitConfig::EXCHANGE);
    amqp_->declareQueue(RabbitConfig::QUEUE);
    amqp_->bindQueue(RabbitConfig::QUEUE, RabbitConfig::EXCHANGE, RabbitConfig::BINDING_KEY);

    std::cout << "[medicos] Escuchando eventos en " << RabbitConfig::QUEUE << "\n";

    amqp_->consume(RabbitConfig::QUEUE,
        [this](const std::string& routingKey, const std::string& body) {
            try {
                auto j = nlohmann::json::parse(body);
                int idMedico = j.value("id_medico", 0);
                if (idMedico <= 0) return;

                std::cout << "[medicos] Evento '" << routingKey
                          << "' para médico " << idMedico << "\n";

                try {
                    auto m = service_->buscarPorId(idMedico);
                    if (!m.disponible) {
                        std::cerr << "[medicos] Advertencia: médico "
                                  << idMedico << " no está disponible (estado: "
                                  << m.estado << ")\n";
                    }
                } catch (const std::exception& e) {
                    std::cerr << "[medicos] Error verificando médico: " << e.what() << "\n";
                }
            } catch (const std::exception& e) {
                std::cerr << "[medicos] Error procesando evento: " << e.what() << "\n";
            }
        });
}
