#pragma once
#include <Juego/Figuras/Figuras.hpp>
#include <Juego/Componentes/IJComponentes.hpp>

namespace IVJ
{
    class EnteVibora : public Triangulo
    {
    public:
        enum class Direccion { Arriba, Abajo, Izquierda, Derecha };

        explicit EnteVibora(float tamLado,
                            const sf::Color& relleno  = sf::Color::Green,
                            const sf::Color& contorno = sf::Color::Black);
        ~EnteVibora() override {}

        void onUpdate(float dt) override;
        void draw(sf::RenderTarget& target, sf::RenderStates state) const override;

        void setDireccion(Direccion d) { direccion = d; }
        Direccion getDireccion() const  { return direccion; }

        float velocidad{80.f};   // pixeles por segundo

    private:
        Direccion direccion{Direccion::Derecha};
        static constexpr int HISTORIAL_MAX = 20;
    };
}