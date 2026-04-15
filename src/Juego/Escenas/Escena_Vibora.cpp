#include "Escena_Vibora.hpp"
#include "../Componentes/IJComponentes.hpp"
#include "../Sistemas/Sistemas.hpp"
#include <Motor/Render/Render.hpp>

namespace IVJ {

    // Función auxiliar para agregar partes al cuerpo
    void Escena_Vibora::agregarParteCuerpo() {
        auto cuerpo = cabeza->getComponente<ICPartesCuerpo>();
        if (!cuerpo) return;

        // Frames de retraso para que comience a seguir a la cabeza
        // Dependiendo de la velocidad (150.f) y los FPS, puedes ajustar este valor.
        int frames_retraso = 15; 
        
        // Crear la figura visual de la parte del cuerpo (Rectángulo verde)
        auto fig = std::make_shared<Rectangulo>(cuerpo->width, cuerpo->height, sf::Color::Green, sf::Color::Black);
        
        // Empaquetar en el nuevo componente ICParte con su temporizador inicializado
        auto nueva_parte = std::make_shared<ICParte>(fig, frames_retraso);
        
        // Posicionar la nueva figura atrás de la última parte o en la cabeza si es la primera
        if (!cuerpo->partes.empty()) {
            nueva_parte->pos->posicion = cuerpo->partes.back()->pos->posicion;
            fig->getTransformada()->posicion = cuerpo->partes.back()->pos->posicion;
        } else {
            nueva_parte->pos->posicion = cabeza->getTransformada()->posicion;
            fig->getTransformada()->posicion = cabeza->getTransformada()->posicion;
        }

        // Agregar la nueva parte al vector de partes del cuerpo
        cuerpo->partes.push_back(nueva_parte);
    }

    void Escena_Vibora::onInit() {
        if (!inicializar) return;

        // --- 1. Registrar Controles ---
        registrarBotones(sf::Keyboard::Scancode::W, "arriba");
        registrarBotones(sf::Keyboard::Scancode::S, "abajo");
        registrarBotones(sf::Keyboard::Scancode::A, "izquierda");
        registrarBotones(sf::Keyboard::Scancode::D, "derecha");

        // --- 2. Crear la Cabeza (EnteVibora) ---
        cabeza = std::make_shared<EnteVibora>(30.f, sf::Color::Cyan, sf::Color::Black);
        cabeza->setPosicion(400.f, 300.f);

        // Velocidad inicial hacia la derecha
        cabeza->getTransformada()->velocidad.x = 150.f;
        cabeza->getTransformada()->velocidad.y = 0.f;

        // --- 3. Agregar Componente ICPartesCuerpo (Paso 5) ---
        auto comp_cuerpo = std::make_shared<ICPartesCuerpo>(30, 30);
        cabeza->addComponente(comp_cuerpo);

        // Iniciar con 3 partes como lo pide la práctica
        agregarParteCuerpo();
        agregarParteCuerpo();
        agregarParteCuerpo();

        // Agregar la cabeza al gestor de objetos de la escena
        
        objetos.getPool().push_back(cabeza);
        inicializar = 0;
    }

    void Escena_Vibora::onUpdate(float dt) {
        // --- Temporizador para agregar partes (Paso 6) ---
        tiempoAcumulado += dt;
        if (tiempoAcumulado >= 3.0f) {
            agregarParteCuerpo();
            tiempoAcumulado = 0.f; // Resetear el timer
        }

        // --- Ejecutar Sistemas Generales ---
        // Sistema de Control (si la cabeza u otros objetos tuvieran IControl clásico)
        for (auto& obj : objetos.getPool()) {
            SistemaControl(*obj, dt);
        }
        
        // Sistema de Movimiento (actualiza la posición en base a la velocidad)
        SistemaMover(objetos.getPool(), dt);

        // Actualizar la lógica interna de cada objeto (aquí se llama a EnteVibora::onUpdate)
        for (auto& obj : objetos.getPool()) {
            obj->onUpdate(dt);
        }
    }

    void Escena_Vibora::onInputs(const CE::Botones& accion) {
        if (accion.getTipo() == CE::Botones::TipoAccion::OnPress) {
            float vel = 150.f;
            auto transform = cabeza->getTransformada();

            // Solo permitir giro perpendicular (evita que la víbora vaya en reversa y se coma a sí misma)
            if (accion.getNombre() == "arriba" && transform->velocidad.y == 0.f) {
                transform->velocidad.x = 0.f;
                transform->velocidad.y = -vel;
            }
            else if (accion.getNombre() == "abajo" && transform->velocidad.y == 0.f) {
                transform->velocidad.x = 0.f;
                transform->velocidad.y = vel;
            }
            else if (accion.getNombre() == "izquierda" && transform->velocidad.x == 0.f) {
                transform->velocidad.x = -vel;
                transform->velocidad.y = 0.f;
            }
            else if (accion.getNombre() == "derecha" && transform->velocidad.x == 0.f) {
                transform->velocidad.x = vel;
                transform->velocidad.y = 0.f;
            }
        }
    }

    void Escena_Vibora::onRender() {
        for (auto& obj : objetos.getPool()) {
            CE::Render::Get().AddToDraw(*obj);
        }
    }
    
    void Escena_Vibora::onFinal() {
        // Lógica para limpiar la escena si es necesario
    }

} // namespace IVJ