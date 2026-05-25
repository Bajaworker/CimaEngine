#pragma once
#include "../Maquinas/FSM.hpp"
#include "../../Motor/Componentes/IComponentes.hpp"
#include "../../Motor/Primitivos/Objetos.hpp"
#include "../Figuras/Figuras.hpp"
#include <vector>
#include <memory>

namespace IVJ
{
    
    template<typename T>
    class Cola
    {
    private:
        struct Nodo
        {
            T dato;
            Nodo* sig{nullptr};
            Nodo(const T& d) : dato{d} {}
        };
        Nodo* frente{nullptr};
        Nodo* final_{nullptr};
        int tam{0};
    public:
        Cola() = default;
        ~Cola() { while(!estaVacia()) desencolar(); }
        Cola(const Cola&) = delete;
        Cola& operator=(const Cola&) = delete;

        void encolar(const T& val)
        {
            Nodo* nuevo = new Nodo(val);
            if(!final_) frente = final_ = nuevo;
            else { final_->sig = nuevo; final_ = nuevo; }
            ++tam;
        }
        void desencolar()
        {
            if(!frente) return;
            Nodo* tmp = frente;
            frente = frente->sig;
            if(!frente) final_ = nullptr;
            delete tmp;
            --tam;
        }
        T& alFrente() { return frente->dato; }
        const T& alFrente() const { return frente->dato; }
        bool estaVacia() const { return tam == 0; }
        int tamanio() const { return tam; }
    };

   
    class ICTimer : public CE::IComponentes
    {
    public:
        explicit ICTimer(int max = 60)
            : CE::IComponentes{}, curr_frame{0}, max_frame{max}
        {}
        ~ICTimer() override {}
        int curr_frame;
        int max_frame;
    };

    
    class ICParte : public CE::IComponentes
    {
    public:
        explicit ICParte(float w, float h,
                         const sf::Color& relleno  = sf::Color::Green,
                         const sf::Color& contorno = sf::Color::Black,
                         int timerMax = 8);
        ~ICParte() override {}

        Cola<CE::Vector2D>          historial;   
        std::shared_ptr<Rectangulo> parte;       
        std::shared_ptr<CE::ITransform> pos;     
        ICTimer                     timer;       
        bool                        hacerAccion; 
    };


    class ICPartesCuerpo : public CE::IComponentes
    {
    public:
        explicit ICPartesCuerpo(int numPartes = 3,
                                int w = 30, int h = 30);
        ~ICPartesCuerpo() override {}

        void agregarParte(const sf::Color& relleno  = sf::Color::Green,
                          const sf::Color& contorno = sf::Color::Black);

        std::vector<std::shared_ptr<ICParte>> partes;
        int width;
        int height;
    };
    class FSM; //refefencia circular
    //Maquina estado componente
    class IMaquinaEstado : public CE::IComponentes
    {
        public:
            explicit IMaquinaEstado();
            ~IMaquinaEstado() override{};
        public:
            std::shared_ptr<FSM> fsm;
    };

    //componente QUEST con un arreglo de int de 8 bit

    class IRayo : public CE::IComponentes
    {
        public:
            explicit IRayo(CE::Vector2D& pos,float& sig,const float magnitud=1.f );
            ~IRayo() override{};
        private:
            float magnitud;
            float& dir;
            CE::Vector2D& lp1;
            CE::Vector2D lp2;
        public:
            CE::Vector2D& getP1() const;
            CE::Vector2D& getP2();
            float getMagnitud() const {return magnitud;}
    };

    class IInteractuable : public CE::IComponentes
    {
        public:
            IInteractuable()=default;
            virtual ~IInteractuable() =default;
            virtual void onInteractuar(CE::Objeto& obj)=0;
        public:
            bool interactuado{false};
    };

    class IIndicador : public IInteractuable
    {
        public:
            explicit IIndicador(const sf::Texture &ref,float escala,Entidad *p, const sf::Color& c);
            virtual ~IIndicador() =default;
            void onInteractuar(CE::Objeto& obj) override;
            void onRender();
        public:
            sf::Sprite sprite;
            sf::Shader shader;
            sf::Color color;
            float escala;
            int frame_activo{0};
            bool activo{false};
        private:
            Entidad* parent;
    };

    class IDialogo : public IInteractuable
    {
        public:
            IDialogo();
            virtual ~IDialogo() = default;
            void onInteractuar(CE::Objeto& obj) override;
            void onRender();
        private:
            std::wstring agregarSaltoLinea(const std::wstring& str, size_t max_len);
        public:
            std::wstring texto;
            int id_texto;
            bool activo{false};
    };

    class IGirar : public CE::IComponentes
    {
        public:
            explicit IGirar(const float ang, const float r, const float vel_horizontal = 60.f);
        public:
            float angulo;
            float radio;
            float velocidad_horizontal;
            float tiempo_acumulado{0.f};
            CE::Vector2D posicion_inicial{0.f, 0.f};
    };

    class IMovimientoVertical : public CE::IComponentes
    {
        public:
            explicit IMovimientoVertical(const float vel = 100.f, const float rango = 100.f, const float vel_horizontal = 50.f);
            ~IMovimientoVertical() override{};
        public:
            float velocidad;
            float rango;
            float velocidad_horizontal;
            float tiempo_acumulado{0.f};
            CE::Vector2D posicion_inicial{0.f, 0.f};
    };

    class IMovimientoOnda : public CE::IComponentes
    {
        public:
            explicit IMovimientoOnda(const float vel = 100.f, const float amplitud = 50.f, const float frecuencia = 5.f, const float vel_horizontal = 80.f);
            ~IMovimientoOnda() override{};
        public:
            float velocidad;
            float amplitud;
            float frecuencia;
            float velocidad_horizontal;
            float tiempo_acumulado{0.f};
            CE::Vector2D posicion_inicial{0.f, 0.f};
    };

    // /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    class TransformComponent : public CE::IComponentes
    {
    public:
        float x{0.f};
        float y{0.f};
        float angle{0.f};
    };

    class VelocityComponent : public CE::IComponentes
    {
    public:
        float x{0.f};
        float y{0.f};
    };

    class InpuntComponent : public CE::IComponentes
    {

    };

    class PlayerStateComponent : public CE::IComponentes
    {

    };

    class SpriteAnimatorComponent : public CE::IComponentes
    {

    };

    class HealthComponent : public CE::IComponentes
    {
    public:
        float current{100.f};
        float max{100.f};
    };

    // 0 = Pistol (infinite ammo, slower cooldown)
    // 1 = AK47   (limited ammo, automatic)
    class WeaponComponent : public CE::IComponentes
    {
    public:
        int   currentWeaponType{0};
        int   currentAmmo{-1};
        int   maxAmmo{-1};
        float fireCooldown{0.f};
        float currentCooldown{0.f};
    };

    class RenderComponent : public CE::IComponentes
    {
    public:
        float    radius{16.f};
        float    width{16.f};
        float    height{16.f};
        sf::Color color{sf::Color::White};
        bool     isCircle{true};
    };

    class InventoryComponent : public CE::IComponentes
    {

    };

    class ZombieBehaviorComponent : public CE::IComponentes
    {

    };

    class DamageValueComponent : public CE::IComponentes
    {

    };

    class SpawnerComponent : public CE::IComponentes
    {

    };

    class ScoreComponent : public CE::IComponentes
    {
    public:
        int points{0};
    };

    class ColliderComponent : public CE::IComponentes
    {

    };

    class InteractionComponent : public CE::IComponentes
    {

    };

    class SpriteComponent : public CE::IComponentes
    {

    };

    class RoundComponent : public CE::IComponentes
    {

    };

    class TimerComponent : public CE::IComponentes
    {

    };

    struct PlayerTag  : public CE::IComponentes {};
    struct ZombieTag  : public CE::IComponentes {};
    struct BulletTag  : public CE::IComponentes {};
    struct ShopTag    : public CE::IComponentes {};

}