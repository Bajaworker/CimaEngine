#include "Escena_Viborita.hpp"
#include <Motor/Primitivos/GestorAssets.hpp>
#include <Motor/Primitivos/GestorEscenas.hpp>
#include <Motor/Render/Render.hpp>
#include <Juego/Figuras/Figuras.hpp>
#include <Juego/objetos/Texto.hpp>
#include <memory>
#include <Juego/Componentes/IJComponentes.hpp>
#include <Juego/Sistemas/Sistemas.hpp>



namespace IVJ
{
    Escena_Viborita::Escena_Viborita()
        :CE::Escena{}
    {
    }

    void Escena_Viborita::onInit()
    {
        if(!inicializar) return;
        registrarBotones(sf::Keyboard::Scancode::W,"arriba");
        registrarBotones(sf::Keyboard::Scancode::A,"izquierda");
        registrarBotones(sf::Keyboard::Scancode::S,"abajo");
        registrarBotones(sf::Keyboard::Scancode::D,"derecha");

        salto = 48.f;
        opcion = 1u;

      


        vibora = std::make_shared<EnteVibora>(40.f, sf::Color::Green, sf::Color::Black);
        vibora->setPosicion(400.f, 300.f);


        auto cuerpo = std::make_shared<ICPartesCuerpo>(5, 50, 50);
        vibora->addComponente(cuerpo);
        objetos.agregarPool(vibora);

        tiempoNuevaParte = 0.f;
    }

    void Escena_Viborita::onFinal()
    {
    }

    void Escena_Viborita::onUpdate(float dt)
    {
        for(auto& obj: objetos.getPool())
        {
            obj->onUpdate(dt);
            SistemaGirar(*obj, dt);
        }


        if(vibora)
        {
            tiempoNuevaParte += dt;
            if(tiempoNuevaParte >= INTERVALO_NUEVA_PARTE)
            {
                tiempoNuevaParte = 0.f;
                auto cuerpo = vibora->getComponente<ICPartesCuerpo>();
                if(cuerpo)
                    cuerpo->agregarParte(sf::Color::Green, sf::Color::Black);
            }
        }
    }

    void Escena_Viborita::onInputs(const CE::Botones& accion)
    {
        switch(accion.getTipo())
        {
            case CE::Botones::TipoAccion::OnPress:
            {
                if(vibora)
                {
                    if(accion.getNombre() == "arriba")
                        vibora->setDireccion(EnteVibora::Direccion::Arriba);
                    else if(accion.getNombre() == "abajo")
                        vibora->setDireccion(EnteVibora::Direccion::Abajo);
                    else if(accion.getNombre() == "izquierda")
                        vibora->setDireccion(EnteVibora::Direccion::Izquierda);
                    else if(accion.getNombre() == "derecha")
                        vibora->setDireccion(EnteVibora::Direccion::Derecha);
                }
                break;
            }
            case CE::Botones::TipoAccion::OnRelease:
            {
                break;
            }
            case CE::Botones::TipoAccion::None:
            {
                break;
            }
        }
    }

    void Escena_Viborita::onRender()
    {
        for(auto& obj: objetos.getPool())
            CE::Render::Get().AddToDraw(*obj);
    }

}