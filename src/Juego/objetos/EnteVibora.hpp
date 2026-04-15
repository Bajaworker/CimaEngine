#pragma once
#include "../Figuras/Figuras.hpp"
#include <deque>

namespace IVJ {
    // La cabeza de la víbora es un Triángulo
    class EnteVibora : public Triangulo {
    public:
        explicit EnteVibora(float tam_lado, const sf::Color& relleno, const sf::Color& contorno);
        ~EnteVibora() override {}

        void onUpdate(float dt) override;
        void draw(sf::RenderTarget& target, sf::RenderStates state) const override;

    private:
        // Historial de posiciones que visitó la cabeza.
        // Parte N se posiciona en historial[RETRASO * (N+1)].
        // mutable porque draw() es const pero necesita leerlo.
        mutable std::deque<CE::Vector2D> historial;
    };
}