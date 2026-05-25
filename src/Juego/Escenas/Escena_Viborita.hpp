#pragma once
#include <Motor/Primitivos/Escena.hpp>
#include <Juego/Figuras/Figuras.hpp>
#include <Juego/objetos/EnteVibora.hpp>
#include <memory>

namespace IVJ
{
    class Escena_Viborita : public CE::Escena
    {
        public:
            explicit Escena_Viborita();
            virtual ~Escena_Viborita(){};
            void onInit() override;
            void onFinal() override;
            void onUpdate(float dt) override;
            void onInputs(const CE::Botones& accion) override;
            void onRender() override;
        private:
            int inicializar{1};
            float salto;
            unsigned int opcion;

          
            std::shared_ptr<EnteVibora> vibora;

            // Temporizador para agregar nueva parte cada 3 seg
            float tiempoNuevaParte{0.f};
            static constexpr float INTERVALO_NUEVA_PARTE = 3.f;
    };
}