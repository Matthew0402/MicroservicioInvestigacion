#include "infrastructure/CitaEventConsumer.hpp"
#include "infrastructure/RabbitConfig.hpp"
#include "json.hpp"
#include <iostream>

CitaEventConsumer::CitaEventConsumer(std::shared_ptr<AmqpConnection>  amqp,
                                     std::shared_ptr<PacienteService> service)
    : amqp_(std::move(amqp)), service_(std::move(service)) {}

void CitaEventConsumer::start() {
    amqp_->declareExchange(RabbitConfig::EXCHANGE);
    amqp_->declareQueue(RabbitConfig::QUEUE);
    amqp_->bindQueue(RabbitConfig::QUEUE, RabbitConfig::EXCHANGE, RabbitConfig::BINDING_KEY);

    std::cout << "[pacientes] Escuchando eventos en " << RabbitConfig::QUEUE << "\n";

    amqp_->consume(RabbitConfig::QUEUE,
        [this](const std::string& routingKey, const std::string& body) {
            try {
                auto j = nlohmann::json::parse(body);
                int idPaciente = j.value("id_paciente", 0);
                if (idPaciente <= 0) return;

                std::cout << "[pacientes] Evento '" << routingKey
                          << "' para paciente " << idPaciente << "\n";

                // Validar que el paciente existe y está activo al recibir cita-agendada
                if (routingKey == "citas.cita-agendada") {
                    try {
                        auto p = service_->buscarPorId(idPaciente);
                        if (p.estado != "ACTIVO") {
                            std::cerr << "[pacientes] Advertencia: paciente "
                                      << idPaciente << " no está ACTIVO\n";
                        }
                    } catch (const std::exception& e) {
                        std::cerr << "[pacientes] Error validando paciente: " << e.what() << "\n";
                    }
                }
            } catch (const std::exception& e) {
                std::cerr << "[pacientes] Error procesando evento: " << e.what() << "\n";
            }
        });
}
