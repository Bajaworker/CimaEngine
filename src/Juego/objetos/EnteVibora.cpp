#include "EnteVibora.hpp"
#include "../Componentes/IJComponentes.hpp"

namespace IVJ {

    EnteVibora::EnteVibora(float tam_lado, const sf::Color& relleno, const sf::Color& contorno)
        : Triangulo(tam_lado, relleno, contorno) {}

    void EnteVibora::onUpdate(float dt) {
        (void)dt;

        // Actualizar visualmente la cabeza (heredado de Triangulo)
        tri_img.setPosition({transform->posicion.x, transform->posicion.y});

        auto cuerpo = getComponente<ICPartesCuerpo>();
        if (!cuerpo || cuerpo->partes.empty()) return;

        // La cabeza alimenta de posiciones a la primera parte (índice 0)
        cuerpo->partes[0]->posiciones.push(transform->posicion);

        // Recorremos todas las partes para actualizar su seguimiento
        for (size_t i = 0; i < cuerpo->partes.size(); i++) {
            auto& p = cuerpo->partes[i];

            // Revisamos el Timer para saber si ya puede empezar a seguir (hacerAccion)
            if (!p->hacerAccion) {
                p->timer->curr_frame++;
                if (p->timer->curr_frame >= p->timer->max_frame) {
                    p->hacerAccion = true;
                }
            }

            // Si ya puede hacer acción y tiene posiciones pendientes de visitar
            if (p->hacerAccion && !p->posiciones.vacia()) {
                
                // Extrae la posición más vieja de la cola
                CE::Vector2D pos_destino = p->posiciones.front();
                p->posiciones.pop();

                // Actualizar la transformación de la parte
                p->pos->posicion = pos_destino;
                
                if (p->parte) {
                    // Mover la figura visual
                    p->parte->getTransformada()->posicion = pos_destino;
                    p->parte->onUpdate(dt); // Asegura que la figura se actualice a la nueva pos
                }

                // Alimentar la cola de posiciones a la SIGUIENTE parte (si existe)
                if (i + 1 < cuerpo->partes.size()) {
                    cuerpo->partes[i + 1]->posiciones.push(pos_destino);
                }
            }
        }
    }

    void EnteVibora::draw(sf::RenderTarget& target, sf::RenderStates state) const {
        auto cuerpo = getComponente<ICPartesCuerpo>();
        if (cuerpo) {
            // Dibujar partes del cuerpo de atrás hacia adelante
            for (int i = cuerpo->partes.size() - 1; i >= 0; i--) {
                if (cuerpo->partes[i]->parte) {
                    cuerpo->partes[i]->parte->draw(target, state);
                }
            }
        }
        // Dibujar la cabeza encima de todo
        Triangulo::draw(target, state);
    }
}