#pragma once
#include "../../Motor/Primitivos/Objetos.hpp"
#include "../../Motor/Componentes/IComponentes.hpp"
#include "../Componentes/IJComponentes.hpp"
#include "../../Motor/Primitivos/CEPool.hpp"
#

namespace IVJ
{
    [[maybe_unused]]void SistemaControl(CE::Objeto&ente, float dt);
    [[maybe_unused]]void SistemaMover(const std::vector<std::shared_ptr<CE::Objeto>>& entes, float dt);
    [[maybe_unused]]void SistemaMover(const std::shared_ptr<CE::Objeto>& objeto, float dt);
    [[maybe_unused]]bool SistemaColAABB(CE::Objeto& A,CE::Objeto& B, bool resolucion =false);
    [[maybe_unused]]bool SistemaColAABBMid(CE::Objeto& A, CE::Objeto& B, bool resolucion =false);
    [[maybe_unused]] void SistemaGirar(CE::Objeto &ente, float dt);
    [[maybe_unused]] void SistemaMovimientoVertical(CE::Objeto &ente, float dt);
    [[maybe_unused]] void SistemaMovimientoOnda(CE::Objeto &ente, float dt);

    [[maybe_unused]]void SistemaSpawn(CE::Pool& spwans);

    [[maybe_unused]]void SistemaPaths(std::vector<std::shared_ptr<CE::Objeto>>& obj);

    [[maybe_unused]]bool checkRayoHit(CE::Objeto& npc, CE::Vector2D& p1, CE::Vector2D& p2);

    //void SistemaDialogos(CE::Objeto& npc);
    [[maybe_unused]]void SistemaDialogos(IVJ::IDialogo* dialogo, CE::Objeto& obj);

    bool revisarDistanciaInteraccion(CE::Objeto& jugador, CE::Objeto& npc, float distancia_maxima);

    //DEBUG
    [[maybe_unused]]void pintarLinea(CE::Vector2D& p1, CE::Vector2D& p2, const sf::Color& color=sf::Color::Red);

    //SISTMAS DE MI JUEGO____________________________________________________________________________________________________________________________________________________
    
    //Gestiona la entrada de el teclado y el raton
    //Escribe en inputComponent
    void InputSystem(CE::Objeto&jugador);
    
    //Aplica la velocidad a la posicicion
    // Lee: Velocity escribe: Transform
    void MovementSystem(std::vector<std::shared_ptr<CE::Objeto>>& entidades, float dt);
    
    //Calcula la direccion de los zombies hacia el jugador
    //Escribe: VelocityComponent del zombie
    void ZombieAISystem(std::vector<std::shared_ptr<CE::Objeto>>& entidades, CE::Objeto jugador);
    
    //Logica de disparo instantaneo
    //Lee: inpunt escribe: HealthComponent del objeto y municion 
    void HitscanSystem(std::vector<std::shared_ptr<CE::Objeto>>& entidades, CE::Objeto jugador);
    
    //Detecta si dos cajas AABB se tocan
    //Retorna "true" si hay choque , "false" si no
    bool CoallisionSystem(CE::Objeto& A, CE::Objeto& B);
    
    //Procesa la muerte de entidades y  resta de salud
    //Lee:HealthComponent  Escribe: HealthComponent
    void DamageSystem(std::vector<std::shared_ptr<CE::Objeto>>& entidades, CE::Objeto& gameManager);
    
    //Gestiona los puntos del jugador
    //Escribe en: ScoreComponent
    void ScoreManagerSystem(CE::Objeto& jugador, int puntos); 
    
    //Cami
    void SpriteAnimatorSystem(std::vector<std::shared_ptr<CE::Objeto>>&entidades, float dt);

    void RoundSystem(CE::Objeto& gameManager, float dt);

    void SpawnerSystem(std::vector<std::shared_ptr<CE::Objeto>>&entidadaes, CE::Objeto& gameManager, float dt);

    void UIsystem(CE::Objeto& jugador, CE::Objeto& gameManager);







}
