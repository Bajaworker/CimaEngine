#pragma once
#include <Motor/Primitivos/Escena.hpp>
#include <Juego/Figuras/Figuras.hpp>
#include <Juego/Componentes/IJComponentes.hpp>
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

namespace IVJ
{
    struct BulletData
    {
        std::shared_ptr<Rectangulo> shape;
        CE::Vector2D                dir;
        float                       damage{0.f};
    };

    class Escena_ZombieArena : public CE::Escena
    {
    public:
        explicit Escena_ZombieArena();
        ~Escena_ZombieArena() override = default;

        void onInit()                            override;
        void onFinal()                           override;
        void onUpdate(float dt)                  override;
        void onInputs(const CE::Botones& accion) override;
        void onRender()                          override;

    private:
        void buildArena();
        void buildPlayer();
        void buildUI();
        void startNextRound();
        void spawnZombie();
        void fireBullet();

        // ── Arena geometry ────────────────────────────────────────────────────
        static constexpr float WALL_THICK = 20.f;
        static constexpr float ARENA_L    = 30.f;
        static constexpr float ARENA_T    = 30.f;
        static constexpr float ARENA_R    = 1050.f;
        static constexpr float ARENA_B    = 640.f;

        // ── Entity sizes ─────────────────────────────────────────────────────
        static constexpr float PLAYER_RADIUS = 16.f;
        static constexpr float ZOMBIE_RADIUS = 16.f;
        static constexpr float BULLET_W      = 14.f;
        static constexpr float BULLET_H      = 5.f;

        // ── Movement ─────────────────────────────────────────────────────────
        static constexpr float PLAYER_SPEED = 230.f;
        static constexpr float ZOMBIE_SPEED = 80.f;
        static constexpr float BULLET_SPEED = 750.f;

        // ── Weapons ──────────────────────────────────────────────────────────
        // Weapon type 0 = Pistol (infinite ammo, slow cooldown)
        // Weapon type 1 = AK47  (limited ammo, fast automatic)
        static constexpr float PISTOL_COOLDOWN = 0.50f;
        static constexpr float AK47_COOLDOWN   = 0.12f;
        static constexpr float PISTOL_DAMAGE   = 50.f;
        static constexpr float AK47_DAMAGE     = 30.f;
        static constexpr int   AK47_MAX_AMMO   = 90;

        // ── Combat ───────────────────────────────────────────────────────────
        static constexpr float ZOMBIE_MELEE_DMG  = 10.f;
        static constexpr float ZOMBIE_MELEE_RATE = 1.0f;

        // ── Rounds ───────────────────────────────────────────────────────────
        static constexpr int   ZOMBIES_PER_ROUND   = 30;
        static constexpr float SPAWN_INTERVAL      = 1.2f;
        static constexpr float BETWEEN_ROUND_SECS  = 5.f;
        static constexpr float ZOMBIE_HP_INCREMENT = 20.f;

        // ── Shop ─────────────────────────────────────────────────────────────
        static constexpr float SHOP_X = 880.f;
        static constexpr float SHOP_Y = 540.f;
        static constexpr float SHOP_W = 80.f;
        static constexpr float SHOP_H = 80.f;

        // ── Player ───────────────────────────────────────────────────────────
        std::shared_ptr<Circulo> m_player;

        // ── Zombies ──────────────────────────────────────────────────────────
        std::vector<std::shared_ptr<Circulo>> m_zombies;
        std::vector<float>                    m_meleeCd;

        // ── Bullets ──────────────────────────────────────────────────────────
        std::vector<BulletData> m_bullets;

        // ── Map ──────────────────────────────────────────────────────────────
        std::vector<std::shared_ptr<Rectangulo>> m_walls;
        std::shared_ptr<Rectangulo>              m_shop;

        // ── Round state ──────────────────────────────────────────────────────
        int   m_round{1};
        int   m_toSpawn{0};
        int   m_alive{0};
        float m_zombieHpMax{100.f};
        float m_spawnTimer{0.f};
        float m_betweenTimer{0.f};
        bool  m_betweenRounds{false};
        bool  m_gameOver{false};
        bool  m_wasInShop{false};

        // ── UI (lazy-init with font, so unique_ptr) ───────────────────────────
        std::unique_ptr<sf::Text> m_txtRound;
        std::unique_ptr<sf::Text> m_txtScore;
        std::unique_ptr<sf::Text> m_txtAmmo;
        std::unique_ptr<sf::Text> m_txtBetween;
        std::unique_ptr<sf::Text> m_txtGameOver;
        std::unique_ptr<sf::Text> m_txtShopHint;

        bool m_initialized{false};
    };
}
