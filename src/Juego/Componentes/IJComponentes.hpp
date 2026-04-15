#pragma once
#include "../../Motor/Componentes/IComponentes.hpp"
#include "../../Motor/Primitivos/Objetos.hpp"
#include "../../Motor/Primitivos/Vector2D.hpp"
#include "../Figuras/Figuras.hpp" 
#include <vector>
#include <memory>
#include <string>
#include <SFML/Graphics.hpp>

namespace IVJ {

    // --- COMPONENTES ORIGINALES (No borrarlos) ---
    class FSM; // Declaración adelantada

    struct IMaquinaEstado : public CE::IComponentes {
        std::shared_ptr<FSM> fsm;
        IMaquinaEstado();
    };

    struct IRayo : public CE::IComponentes {
        float magnitud;
        float dir;
        CE::Vector2D lp1;
        CE::Vector2D lp2;
        IRayo(CE::Vector2D& pos, float& sig, const float magnitud);
        CE::Vector2D& getP1() const;
        CE::Vector2D& getP2();
    };

    struct IInteractuable : public CE::IComponentes {
        virtual void onInteractuar(CE::Objeto& obj) = 0;
    };

    struct IDialogo : public IInteractuable {
        std::wstring texto;
        int id_texto;
        IDialogo();
        void onInteractuar(CE::Objeto& obj) override;
    };

    struct IIndicador : public IInteractuable {
        bool activo;
        sf::Sprite sprite;
        sf::Color color;
        float escala;
        sf::Shader shader;
        CE::Objeto* parent;
        IIndicador(CE::Objeto* p, sf::Texture& ref, const sf::Color& c, float escala);
        void onInteractuar(CE::Objeto& obj) override;
        void onRender();
    };

    struct IGirar : public CE::IComponentes {
        float angulo;
        float radio;
        IGirar(const float ang, const float r);
    };


    // --- 1. ESTRUCTURA DE COLA PROPIA (Sin usar std::queue) ---
    template<typename T>
    class MiCola {
    private:
        struct Nodo {
            T dato;
            Nodo* sig;
            Nodo(T d) : dato(d), sig(nullptr) {}
        };
        Nodo* frente;
        Nodo* final;
        int tam;
    public:
        MiCola() : frente(nullptr), final(nullptr), tam(0) {}
        ~MiCola() { while (!vacia()) pop(); }
        
        void push(T d) {
            Nodo* n = new Nodo(d);
            if (vacia()) frente = final = n;
            else { final->sig = n; final = n; }
            tam++;
        }
        
        void pop() {
            if (vacia()) return;
            Nodo* temp = frente;
            frente = frente->sig;
            if (!frente) final = nullptr;
            delete temp;
            tam--;
        }
        
        T front() { return frente ? frente->dato : T{}; }
        bool vacia() { return frente == nullptr; }
    };

    // --- 2. COMPONENTES NUEVOS PARA LA VÍBORA ---

    struct ICTimer : public CE::IComponentes {
        int curr_frame;
        int max_frame;
        ICTimer(int max_f = 0) : curr_frame(0), max_frame(max_f) {}
    };

    // ¡Aquí está la "s" en IComponentes!
    struct ICParte : public CE::IComponentes {
        MiCola<CE::Vector2D> posiciones;          
        std::shared_ptr<IVJ::Figuras> parte;      
        std::shared_ptr<CE::ITransform> pos;      
        std::shared_ptr<ICTimer> timer;           
        bool hacerAccion;                         

        ICParte(std::shared_ptr<IVJ::Figuras> fig, int max_f) {
            parte = fig;
            pos = std::make_shared<CE::ITransform>();
            timer = std::make_shared<ICTimer>(max_f);
            hacerAccion = false;
        }
    };

    struct ICPartesCuerpo : public CE::IComponentes {
        std::vector<std::shared_ptr<ICParte>> partes; 
        int width;                                    
        int height;                                   

        ICPartesCuerpo(int w, int h) : width(w), height(h) {}
    };

}