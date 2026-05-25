#include "Juego.hpp"
#include <iostream>
#include <SFML/Graphics.hpp>
#include "../Motor/Primitivos/GestorEscenas.hpp"
#include "../Motor/Primitivos/GestorAssets.hpp"
#include <Juego/Escenas/Escena_ZombieArena.hpp>
#include <Juego/objetos/Entidad.hpp>

namespace IVJ
{

Juego::Juego() : CE::GameLayer{} { termino = false; }

void Juego::OnInit(void)
{
    std::cout << "Inicializando Juego\n";
    CE::GestorEscenas::Get().registrarEscena(
        "ZombieArena", std::make_shared<Escena_ZombieArena>());
    CE::GestorEscenas::Get().cambiarEscena("ZombieArena");
    escena_actual = &CE::GestorEscenas::Get().getEscenaActual();
}

void Juego::OnInputs()
{
    // Continuous key polling is handled inside Escena_ZombieArena::onUpdate()
}

void Juego::OnInputs(std::optional<sf::Event>& eventos)
{
    if(eventos->getIf<sf::Event::Closed>())
        termino = true;
}

void Juego::OnInputs(CE::InputBuffer& buffer)
{
    while(!buffer.estaVacio())
    {
        auto evento_ptr = buffer.popData();
        if(!evento_ptr) continue;
        auto& evento = *evento_ptr;
        if(evento.getIf<sf::Event::Closed>())
        {
            termino = true;
            break;
        }
    }
}

void Juego::OnUpdate(float dt)
{
    escena_actual = &CE::GestorEscenas::Get().getEscenaActual();
    escena_actual->onUpdate(dt);
}

void Juego::OnRender()
{
    escena_actual->onRender();
}

} // namespace IVJ
