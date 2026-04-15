#pragma once
#include <Motor/Primitivos/Escena.hpp>
#include "../objetos/EnteVibora.hpp"
#include <memory>

namespace IVJ {
    class Escena_Vibora : public CE::Escena {
    public:
        explicit Escena_Vibora() : CE::Escena{} {}
        virtual ~Escena_Vibora() {}

        void onInit() override;
        void onFinal() override;
        void onUpdate(float dt) override;
        void onInputs(const CE::Botones& accion) override;
        void onRender() override;

    private:
        int inicializar{1};
        std::shared_ptr<EnteVibora> cabeza;
        float tiempoAcumulado{0.f};
        void agregarParteCuerpo();
    };
}