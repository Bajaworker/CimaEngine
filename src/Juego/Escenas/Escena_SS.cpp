#include "Escena_SS.hpp"
#include <Juego/Figuras/Figuras.hpp>
#include <Juego/objetos/Texto.hpp>
#include <Motor/Render/Render.hpp>
#include <Motor/Primitivos/GestorAssets.hpp>
#include <Motor/GUI/GLogger.hpp>
#include <Juego/Sistemas/Sistemas.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>

namespace IVJ
{
    Escena_SS::Escena_SS(std::shared_ptr<Entidad>& pref)
        : CE::Escena{}, jugador_ref{pref}
    {
    }
            
    void Escena_SS::onInit()
    {
        if(!inicializar)
            return;

        std::ifstream mi_archivo{ASSETS "/config/figuras.txt"};


        std::string tipo;

        while (mi_archivo >> tipo)
        {
            float px{}, py{};
            float param1{}, param2{};   
            int fr{}, fg{}, fb{};
            int cr{}, cg{}, cb{};

            if (tipo == "Rectangulo")
            {
                mi_archivo >> px >> py >> param1 >> param2
                           >> fr >> fg >> fb
                           >> cr >> cg >> cb;

                auto fig = std::make_shared<Rectangulo>(
                    param1, param2,
                    sf::Color(fr, fg, fb, 255),
                    sf::Color(cr, cg, cb, 255));
                fig->setPosicion(px, py);
                // Agregar movimiento vertical (arriba-abajo) + avance a la derecha
                fig->addComponente(std::make_shared<IMovimientoVertical>(3.0f, 50.f, 80.f));
                objetos.agregarPool(fig);
            }
            else if (tipo == "Circulo")
            {
                mi_archivo >> px >> py >> param1
                           >> fr >> fg >> fb
                           >> cr >> cg >> cb;

                auto fig = std::make_shared<Circulo>(
                    param1,
                    sf::Color(fr, fg, fb, 255),
                    sf::Color(cr, cg, cb, 255));
                fig->setPosicion(px, py);
                // Agregar movimiento circular + avance a la derecha
                fig->addComponente(std::make_shared<IGirar>(0.f, 75.f, 60.f));
                objetos.agregarPool(fig);
            }
            else if (tipo == "Triangulo")
            {
                mi_archivo >> px >> py >> param1
                           >> fr >> fg >> fb
                           >> cr >> cg >> cb;

                auto fig = std::make_shared<Triangulo>(
                    param1,
                    sf::Color(fr, fg, fb, 255),
                    sf::Color(cr, cg, cb, 255));
                fig->setPosicion(px, py);
                // Agregar movimiento de onda + avance a la derecha
                fig->addComponente(std::make_shared<IMovimientoOnda>(3.5f, 60.f, 3.5f, 100.f));
                objetos.agregarPool(fig);
            }
        }

        inicializar = 0;
    }

    void Escena_SS::onFinal()
    {
    }

    void Escena_SS::onUpdate(float dt)
    {   
        for(auto &obj : objetos.getPool())
        {
            obj->onUpdate(dt);
            SistemaMovimientoVertical(*obj, dt);
            SistemaMovimientoOnda(*obj, dt);
            SistemaGirar(*obj, dt);
        }
    }

    void Escena_SS::onInputs(const CE::Botones& accion)
    {
        (void)accion;
    }

    void Escena_SS::onRender()
    {
        for(auto &obj : objetos.getPool())
            CE::Render::Get().AddToDraw(*obj);
    }
}