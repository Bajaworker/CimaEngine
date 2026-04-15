#include "Escena_SS.hpp"
#include "../Sistemas/Sistemas.hpp"
#include <Juego/Figuras/Figuras.hpp>
#include <Juego/objetos/Texto.hpp>
#include <Motor/Render/Render.hpp>
#include <Motor/Primitivos/GestorAssets.hpp>
#include <Motor/GUI/GLogger.hpp>
#include <iostream>
#include <fstream>
#include <string>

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
        
        // --- Figuras de Prueba Iniciales ---
        figura = std::make_shared<Rectangulo>(100.f, 200.f, sf::Color::Blue, sf::Color::White);
        figura->setPosicion(500,500);
        // CORRECCIÓN: Le damos velocidad en X y en Y
        figura->getTransformada()->velocidad.x = 100.f; 
        figura->getTransformada()->velocidad.y = -50.f;

        auto figura2 = std::make_shared<Rectangulo>(
            300.f, 150.f, sf::Color::Green, sf::Color::Yellow);
        figura2->setPosicion(100,100);
        figura2->getTransformada()->velocidad.x = -80.f;
        figura2->getTransformada()->velocidad.y = 120.f;

        auto figura3 = std::make_shared<Circulo>(
            50.f, sf::Color(255,0,255,255), sf::Color::Black);
        figura3->setPosicion(800,250);
        figura3->getTransformada()->velocidad.x = 150.f;
        figura3->getTransformada()->velocidad.y = 150.f;

        objetos.agregarPool(figura);
        objetos.agregarPool(figura2);
        objetos.agregarPool(figura3);


        // --- Lectura de figuras.txt ---
        std::ifstream mi_archivo{ASSETS "/config/figuras.txt"};

        if (!mi_archivo.is_open()) {
            std::cerr << "Error: No se pudo abrir figuras.txt en assets/config/\n";
        } else {
            std::string tipo;
            while(mi_archivo >> tipo) {
                float px, py;
                int fr, fg, fb, cr, cg, cb; 

                mi_archivo >> px >> py;

                if (tipo == "Rectangulo" || tipo == "Rectángulo") {
                    float w, h;
                    mi_archivo >> w >> h >> fr >> fg >> fb >> cr >> cg >> cb;
                    
                    auto rect = std::make_shared<Rectangulo>(
                        w, h, sf::Color(fr, fg, fb), sf::Color(cr, cg, cb)
                    );
                    rect->setPosicion(px, py);
                    // Damos velocidad a la figura del archivo
                    rect->getTransformada()->velocidad.x = 200.f; 
                    rect->getTransformada()->velocidad.y = 0.f;
                    objetos.agregarPool(rect);
                    
                } 
                else if (tipo == "Circulo" || tipo == "Círculo") {
                    float radio;
                    mi_archivo >> radio >> fr >> fg >> fb >> cr >> cg >> cb;
                    
                    auto circ = std::make_shared<Circulo>(
                        radio, sf::Color(fr, fg, fb), sf::Color(cr, cg, cb)
                    );
                    circ->setPosicion(px, py);
                    circ->getTransformada()->velocidad.x = -150.f; 
                    circ->getTransformada()->velocidad.y = 50.f;
                    objetos.agregarPool(circ);
                    
                } 
                else if (tipo == "Triangulo" || tipo == "Triángulo") {
                    float tam_lado;
                    mi_archivo >> tam_lado >> fr >> fg >> fb >> cr >> cg >> cb;
                    
                    auto tri = std::make_shared<Triangulo>(
                        tam_lado, sf::Color(fr, fg, fb), sf::Color(cr, cg, cb)
                    );
                    tri->setPosicion(px, py);
                    tri->getTransformada()->velocidad.x = 0.f; 
                    tri->getTransformada()->velocidad.y = -200.f;
                    objetos.agregarPool(tri);
                }
            }
        }

        inicializar = 0;
    }

    void Escena_SS::onFinal() {}

    void Escena_SS::onUpdate(float dt)
    {   
        SistemaMover(objetos.getPool(), dt);

        for(auto &obj : objetos.getPool()) {
            obj->onUpdate(dt);
        }
    }

    void Escena_SS::onInputs(const CE::Botones& accion) { (void)accion; }

    void Escena_SS::onRender()
    {
        for(auto &obj : objetos.getPool())
            CE::Render::Get().AddToDraw(*obj);
    }
}