#pragma once
#include <Motor/Primitivos/Escena.hpp>
#include <Juego/Componentes/IJComponentes.hpp>
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <optional>
#include <array>

namespace IVJ
{
    // ── ZombieData ────────────────────────────────────────────────────────────
    struct ZombieData
    {
        CE::Vector2D          pos;
        float                 hp{0.f};
        float                 hpMax{0.f};
        float                 meleeCd{0.f};
        std::optional<sf::Sprite> sprite;
    };

    // ── BulletData ────────────────────────────────────────────────────────────
    struct BulletData
    {
        CE::Vector2D       pos;
        CE::Vector2D       dir;
        float              damage{0.f};
        sf::RectangleShape shape;
    };

    // ─────────────────────────────────────────────────────────────────────────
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
        void loadTextures();
        void buildArena();
        void buildPlayer();
        void buildUI();
        void startNextRound();
        void spawnZombie();
        void fireBullet();

        // ── Arena geometry ────────────────────────────────────────────────────
        static constexpr float TILE_SIZE  = 64.f;
        static constexpr float WALL_THICK = 20.f;
        static constexpr float ARENA_L    = 30.f;
        static constexpr float ARENA_T    = 30.f;
        static constexpr float ARENA_R    = 1050.f;
        static constexpr float ARENA_B    = 640.f;

        // ── Texture / sprite dimensions ───────────────────────────────────────
        static constexpr float PLAYER_W  = 51.f;   // survivor1_gun / machine
        static constexpr float PLAYER_H  = 43.f;
        static constexpr float ZOMBIE_W  = 35.f;   // hitman1_hold (tinted green)
        static constexpr float ZOMBIE_H  = 43.f;
        static constexpr float WICON_W   = 33.f;   // weapon_machine icon
        static constexpr float WICON_H   = 10.f;

        // ── Collision half-extents (approx circle radii) ──────────────────────
        static constexpr float PLAYER_HCOL = 16.f;
        static constexpr float ZOMBIE_HCOL = 16.f;

        // ── Bullet shape ──────────────────────────────────────────────────────
        static constexpr float BULLET_W = 14.f;
        static constexpr float BULLET_H =  5.f;

        // ── Movement ─────────────────────────────────────────────────────────
        static constexpr float PLAYER_SPEED = 230.f;
        static constexpr float ZOMBIE_SPEED =  80.f;
        static constexpr float BULLET_SPEED = 750.f;

        // ── Weapons ──────────────────────────────────────────────────────────
        // type 0 = Pistol  (infinite ammo, slow cooldown)
        // type 1 = AK47    (limited ammo, fast automatic)
        static constexpr float PISTOL_COOLDOWN = 0.50f;
        static constexpr float AK47_COOLDOWN   = 0.12f;
        static constexpr float PISTOL_DAMAGE   = 50.f;
        static constexpr float AK47_DAMAGE     = 30.f;
        static constexpr int   AK47_MAX_AMMO   = 90;

        // ── Combat ───────────────────────────────────────────────────────────
        static constexpr float ZOMBIE_MELEE_DMG  = 10.f;
        static constexpr float ZOMBIE_MELEE_RATE =  1.0f;

        // ── Rounds ───────────────────────────────────────────────────────────
        static constexpr int   ZOMBIES_PER_ROUND   = 30;
        static constexpr float SPAWN_INTERVAL      = 1.2f;
        static constexpr float BETWEEN_ROUND_SECS  = 5.f;
        static constexpr float ZOMBIE_HP_INCREMENT = 20.f;

        // ── Shop zone (gameplay centre + half-extents) ────────────────────────
        static constexpr float SHOP_X = 880.f;
        static constexpr float SHOP_Y = 540.f;
        static constexpr float SHOP_HE = 48.f;   // half-extent for interaction

        // ── Textures loaded into GestorAssets (keys) ──────────────────────────
        //   "player_gun"    "player_machine"    "zombie"
        //   "floor"         "shop_floor"        "weapon_icon"
        bool m_texturesLoaded{false};

        // ── Player ───────────────────────────────────────────────────────────
        std::optional<sf::Sprite> m_playerSprite;
        CE::Vector2D              m_playerPos;
        int                       m_prevWeaponType{-1};
        HealthComponent           m_playerHealth;
        WeaponComponent           m_playerWeapon;
        ScoreComponent            m_playerScore;

        // ── Zombies ──────────────────────────────────────────────────────────
        std::vector<ZombieData>  m_zombies;

        // ── Bullets ──────────────────────────────────────────────────────────
        std::vector<BulletData>  m_bullets;

        // ── Map ──────────────────────────────────────────────────────────────
        std::vector<sf::Sprite>           m_floorSprites;
        std::optional<sf::Sprite>         m_shopFloorSprite;
        std::optional<sf::Sprite>         m_weaponIconSprite;
        std::array<sf::RectangleShape, 4> m_walls;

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

        // ── UI ───────────────────────────────────────────────────────────────
        std::unique_ptr<sf::Text> m_txtRound;
        std::unique_ptr<sf::Text> m_txtScore;
        std::unique_ptr<sf::Text> m_txtAmmo;
        std::unique_ptr<sf::Text> m_txtBetween;
        std::unique_ptr<sf::Text> m_txtGameOver;
        std::unique_ptr<sf::Text> m_txtShopHint;

        bool m_initialized{false};
    };
}
