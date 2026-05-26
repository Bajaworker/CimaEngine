#include "Escena_ZombieArena.hpp"
#include <Motor/Primitivos/GestorAssets.hpp>
#include <Motor/Render/Render.hpp>
#include <string>
#include <cmath>
#include <cstdlib>
#include <algorithm>

// π/2  (C++17 – avoid M_PI_2 portability issues)
static constexpr float HALF_PI = 1.5707963268f;

namespace IVJ
{

// ─────────────────────────────────────────────────────────────────────────────
Escena_ZombieArena::Escena_ZombieArena() : CE::Escena{} {}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::onInit()
{
    loadTextures();          // idempotent – skips if already done
    if(m_initialized) return;
    m_initialized = true;
    buildArena();
    buildPlayer();
    buildUI();
    startNextRound();
}

void Escena_ZombieArena::onFinal() {}
void Escena_ZombieArena::onInputs(const CE::Botones& /*accion*/) {}

// ─────────────────────────────────────────────────────────────────────────────
// loadTextures – called once; subsequent calls are no-ops
// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::loadTextures()
{
    if(m_texturesLoaded) return;
    m_texturesLoaded = true;

    auto& ga = CE::GestorAssets::Get();
    const CE::Vector2D z{0.f, 0.f};

    ga.agregarTextura("player_gun",     ASSETS "/atlas/PNG/Survivor 1/survivor1_gun.png",     z, z);
    ga.agregarTextura("player_machine", ASSETS "/atlas/PNG/Survivor 1/survivor1_machine.png", z, z);
    // No Zombie1 pack in repo – Hitman1 hold + green tint used as zombie
    ga.agregarTextura("zombie",         ASSETS "/atlas/PNG/Hitman 1/hitman1_hold.png",        z, z);
    ga.agregarTextura("floor",          ASSETS "/atlas/PNG/Tiles/tile_01.png",                z, z);
    ga.agregarTextura("shop_floor",     ASSETS "/atlas/PNG/Tiles/tile_08.png",                z, z);
    ga.agregarTextura("weapon_icon",    ASSETS "/atlas/PNG/weapon_machine.png",               z, z);
}

// ─────────────────────────────────────────────────────────────────────────────
// buildArena – floor tiles, shop tile + weapon icon, border walls
// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::buildArena()
{
    m_zombies.clear();
    m_bullets.clear();
    m_floorSprites.clear();

    m_round         = 1;
    m_zombieHpMax   = 100.f;
    m_toSpawn       = 0;
    m_alive         = 0;
    m_spawnTimer    = 0.f;
    m_betweenTimer  = 0.f;
    m_betweenRounds = false;
    m_gameOver      = false;
    m_wasInShop     = false;

    auto& ga = CE::GestorAssets::Get();

    // ── Floor tiling ──────────────────────────────────────────────────────────
    int tilesW = (int)std::ceil((ARENA_R - ARENA_L) / TILE_SIZE);
    int tilesH = (int)std::ceil((ARENA_B - ARENA_T) / TILE_SIZE);
    m_floorSprites.reserve((size_t)(tilesW * tilesH));

    // Snap shop to nearest tile column / row
    int shopCol = (int)((SHOP_X - ARENA_L) / TILE_SIZE);
    int shopRow = (int)((SHOP_Y - ARENA_T) / TILE_SIZE);

    for(int row = 0; row < tilesH; ++row)
    {
        for(int col = 0; col < tilesW; ++col)
        {
            float tx = ARENA_L + col * TILE_SIZE;
            float ty = ARENA_T + row * TILE_SIZE;

            // Shop tile replaces the floor tile at its grid position
            if(col == shopCol && row == shopRow) continue;

            sf::Sprite s(ga.getTextura("floor"));
            s.setPosition({tx, ty});
            m_floorSprites.push_back(std::move(s));
        }
    }

    // ── Shop floor tile ───────────────────────────────────────────────────────
    {
        float stx = ARENA_L + shopCol * TILE_SIZE;
        float sty = ARENA_T + shopRow * TILE_SIZE;
        m_shopFloorSprite.emplace(ga.getTextura("shop_floor"));
        m_shopFloorSprite->setPosition({stx, sty});

        // Weapon icon centred on the shop tile
        float cx = stx + TILE_SIZE * 0.5f;
        float cy = sty + TILE_SIZE * 0.5f;
        m_weaponIconSprite.emplace(ga.getTextura("weapon_icon"));
        m_weaponIconSprite->setOrigin({WICON_W * 0.5f, WICON_H * 0.5f});
        m_weaponIconSprite->setPosition({cx, cy});
    }

    // ── Border walls (dark-grey sf::RectangleShape, top-left origin) ─────────
    float arenaW   = ARENA_R - ARENA_L;
    float arenaH   = ARENA_B - ARENA_T;
    float fullW    = arenaW + WALL_THICK * 2.f;
    sf::Color wall_col{55, 55, 55};

    // Top
    m_walls[0].setSize({fullW, WALL_THICK});
    m_walls[0].setPosition({ARENA_L - WALL_THICK, ARENA_T - WALL_THICK});
    m_walls[0].setFillColor(wall_col);
    // Bottom
    m_walls[1].setSize({fullW, WALL_THICK});
    m_walls[1].setPosition({ARENA_L - WALL_THICK, ARENA_B});
    m_walls[1].setFillColor(wall_col);
    // Left
    m_walls[2].setSize({WALL_THICK, arenaH});
    m_walls[2].setPosition({ARENA_L - WALL_THICK, ARENA_T});
    m_walls[2].setFillColor(wall_col);
    // Right
    m_walls[3].setSize({WALL_THICK, arenaH});
    m_walls[3].setPosition({ARENA_R, ARENA_T});
    m_walls[3].setFillColor(wall_col);
}

// ─────────────────────────────────────────────────────────────────────────────
// buildPlayer – sprite + components (pistol default)
// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::buildPlayer()
{
    m_playerPos = { (ARENA_L + ARENA_R) * 0.5f, (ARENA_T + ARENA_B) * 0.5f };

    m_playerHealth  = HealthComponent{};
    m_playerHealth.current = m_playerHealth.max = 100.f;

    m_playerWeapon  = WeaponComponent{};
    m_playerWeapon.currentWeaponType = 0;   // Pistol
    m_playerWeapon.currentAmmo       = -1;  // infinite
    m_playerWeapon.maxAmmo           = -1;
    m_playerWeapon.fireCooldown      = PISTOL_COOLDOWN;
    m_playerWeapon.currentCooldown   = 0.f;

    m_playerScore   = ScoreComponent{};
    m_prevWeaponType = -1;          // force sprite init on first frame
}

// ─────────────────────────────────────────────────────────────────────────────
// buildUI
// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::buildUI()
{
    auto& font = CE::GestorAssets::Get().getFont("default_font");

    m_txtRound    = std::make_unique<sf::Text>(font, "Round: 1",                         20u);
    m_txtScore    = std::make_unique<sf::Text>(font, "Score: 0",                         20u);
    m_txtAmmo     = std::make_unique<sf::Text>(font, "Pistol  |  Ammo: INF",             20u);
    m_txtBetween  = std::make_unique<sf::Text>(font, "",                                  30u);
    m_txtGameOver = std::make_unique<sf::Text>(font, "GAME OVER  -  Press R to restart", 38u);
    m_txtShopHint = std::make_unique<sf::Text>(font, "AK47 SHOP",                        14u);

    m_txtRound->setFillColor(sf::Color::Red);
    m_txtScore->setFillColor(sf::Color::White);
    m_txtAmmo->setFillColor(sf::Color::White);
    m_txtBetween->setFillColor(sf::Color::Yellow);
    m_txtGameOver->setFillColor(sf::Color::Red);
    m_txtShopHint->setFillColor(sf::Color::Cyan);

    float uiY = ARENA_B + WALL_THICK + 6.f;
    m_txtRound->setPosition(sf::Vector2f{ ARENA_L,         uiY });
    m_txtScore->setPosition(sf::Vector2f{ ARENA_L + 210.f, uiY });
    m_txtAmmo ->setPosition(sf::Vector2f{ ARENA_L + 440.f, uiY });
    m_txtBetween->setPosition(sf::Vector2f{
        (ARENA_L + ARENA_R) * 0.5f - 200.f,
        (ARENA_T + ARENA_B) * 0.5f - 20.f });

    // Shop hint above the shop tile
    int shopCol = (int)((SHOP_X - ARENA_L) / TILE_SIZE);
    int shopRow = (int)((SHOP_Y - ARENA_T) / TILE_SIZE);
    m_txtShopHint->setPosition(sf::Vector2f{
        ARENA_L + shopCol * TILE_SIZE,
        ARENA_T + shopRow * TILE_SIZE - 20.f });

    // Game-over banner – centred on arena
    auto gb = m_txtGameOver->getLocalBounds();
    m_txtGameOver->setOrigin(sf::Vector2f{
        gb.position.x + gb.size.x * 0.5f,
        gb.position.y + gb.size.y * 0.5f });
    m_txtGameOver->setPosition(sf::Vector2f{
        (ARENA_L + ARENA_R) * 0.5f,
        (ARENA_T + ARENA_B) * 0.5f });
}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::startNextRound()
{
    m_zombies.clear();
    m_bullets.clear();
    m_toSpawn       = ZOMBIES_PER_ROUND;
    m_alive         = 0;
    m_spawnTimer    = 0.f;
    m_betweenRounds = false;
    m_betweenTimer  = 0.f;
}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::spawnZombie()
{
    if(m_toSpawn <= 0) return;

    const float IL = ARENA_L + ZOMBIE_HCOL + 2.f;
    const float IR = ARENA_R - ZOMBIE_HCOL - 2.f;
    const float IT = ARENA_T + ZOMBIE_HCOL + 2.f;
    const float IB = ARENA_B - ZOMBIE_HCOL - 2.f;

    float px, py;
    switch(std::rand() % 4)
    {
        case 0:  px = IL + (float)(std::rand() % (int)(IR-IL)); py = IT; break;
        case 1:  px = IL + (float)(std::rand() % (int)(IR-IL)); py = IB; break;
        case 2:  px = IL; py = IT + (float)(std::rand() % (int)(IB-IT)); break;
        default: px = IR; py = IT + (float)(std::rand() % (int)(IB-IT)); break;
    }

    ZombieData zd;
    zd.pos   = {px, py};
    zd.hp    = zd.hpMax = m_zombieHpMax;

    // Sprite – hitman1_hold tinted green to act as zombie stand-in
    zd.sprite.emplace(CE::GestorAssets::Get().getTextura("zombie"));
    zd.sprite->setOrigin({ZOMBIE_W * 0.5f, ZOMBIE_H * 0.5f});
    zd.sprite->setColor(sf::Color(120, 210, 100));   // green tint
    zd.sprite->setPosition({px, py});

    m_zombies.push_back(std::move(zd));
    --m_toSpawn;
    ++m_alive;
}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::fireBullet()
{
    if(m_playerWeapon.currentCooldown > 0.f) return;

    // AK47 out of ammo → revert to pistol
    if(m_playerWeapon.currentWeaponType == 1 && m_playerWeapon.currentAmmo <= 0)
    {
        m_playerWeapon.currentWeaponType = 0;
        m_playerWeapon.currentAmmo       = -1;
        m_playerWeapon.maxAmmo           = -1;
        m_playerWeapon.fireCooldown      = PISTOL_COOLDOWN;
        m_playerWeapon.currentCooldown   = PISTOL_COOLDOWN;
        return;
    }

    if(m_playerWeapon.currentWeaponType == 1) --m_playerWeapon.currentAmmo;
    m_playerWeapon.currentCooldown = m_playerWeapon.fireCooldown;

    auto& win  = CE::Render::Get().GetVentana();
    auto  mpos = sf::Mouse::getPosition(win);
    float dx   = (float)mpos.x - m_playerPos.x;
    float dy   = (float)mpos.y - m_playerPos.y;
    float len  = std::sqrt(dx * dx + dy * dy);
    if(len < 0.001f) return;

    CE::Vector2D dir{dx / len, dy / len};
    float damage = (m_playerWeapon.currentWeaponType == 1) ? AK47_DAMAGE : PISTOL_DAMAGE;

    // Yellow rotated rectangle – no texture
    BulletData bd;
    bd.pos    = { m_playerPos.x + dir.x * (PLAYER_HCOL + 2.f),
                  m_playerPos.y + dir.y * (PLAYER_HCOL + 2.f) };
    bd.dir    = dir;
    bd.damage = damage;
    bd.shape  = sf::RectangleShape({BULLET_W, BULLET_H});
    bd.shape.setFillColor(sf::Color::Yellow);
    bd.shape.setOrigin({BULLET_W * 0.5f, BULLET_H * 0.5f});
    float angleDeg = std::atan2(dir.y, dir.x) * (180.f / 3.14159265f);
    bd.shape.setRotation(sf::degrees(angleDeg));
    bd.shape.setPosition({bd.pos.x, bd.pos.y});

    m_bullets.push_back(std::move(bd));
}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::onUpdate(float dt)
{
    // ── Restart ────────────────────────────────────────────────────────────
    if(m_gameOver)
    {
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::R))
        {
            m_initialized = false;
            m_playerSprite.reset();
            onInit();
        }
        return;
    }

    // ── Between-round countdown ────────────────────────────────────────────
    if(m_betweenRounds)
    {
        m_betweenTimer -= dt;
        int secs = std::max(1, (int)std::ceil(m_betweenTimer));
        m_txtBetween->setString(
            "Round " + std::to_string(m_round + 1) +
            " starts in " + std::to_string(secs) + "s");

        if(m_betweenTimer <= 0.f)
        {
            ++m_round;
            m_zombieHpMax += ZOMBIE_HP_INCREMENT;
            startNextRound();
            m_txtBetween->setString("");
        }
        return;
    }

    // ── Spawn ──────────────────────────────────────────────────────────────
    if(m_toSpawn > 0)
    {
        m_spawnTimer -= dt;
        if(m_spawnTimer <= 0.f)
        {
            spawnZombie();
            m_spawnTimer = SPAWN_INTERVAL;
        }
    }

    // ── Player movement ────────────────────────────────────────────────────
    float vx = 0.f, vy = 0.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W)) vy -= 1.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S)) vy += 1.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A)) vx -= 1.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D)) vx += 1.f;
    float vlen = std::sqrt(vx * vx + vy * vy);
    if(vlen > 0.f) { vx /= vlen; vy /= vlen; }

    m_playerPos.x = std::max(ARENA_L + PLAYER_HCOL,
                    std::min(ARENA_R - PLAYER_HCOL, m_playerPos.x + vx * PLAYER_SPEED * dt));
    m_playerPos.y = std::max(ARENA_T + PLAYER_HCOL,
                    std::min(ARENA_B - PLAYER_HCOL, m_playerPos.y + vy * PLAYER_SPEED * dt));

    // ── Player sprite: texture swap + position + mouse-aim rotation ────────
    {
        if(m_playerWeapon.currentWeaponType != m_prevWeaponType)
        {
            const std::string key = (m_playerWeapon.currentWeaponType == 0)
                                    ? "player_gun" : "player_machine";
            m_playerSprite.emplace(CE::GestorAssets::Get().getTextura(key));
            m_playerSprite->setOrigin({PLAYER_W * 0.5f, PLAYER_H * 0.5f});
            m_prevWeaponType = m_playerWeapon.currentWeaponType;
        }

        auto& win  = CE::Render::Get().GetVentana();
        auto  mpos = sf::Mouse::getPosition(win);
        float mdx  = (float)mpos.x - m_playerPos.x;
        float mdy  = (float)mpos.y - m_playerPos.y;
        // atan2 gives angle from +x axis; +HALF_PI converts to top-facing sprite
        float aim  = std::atan2(mdy, mdx) + HALF_PI;

        m_playerSprite->setPosition({m_playerPos.x, m_playerPos.y});
        m_playerSprite->setRotation(sf::radians(aim));
    }

    // ── Weapon cooldown ────────────────────────────────────────────────────
    if(m_playerWeapon.currentCooldown > 0.f)
        m_playerWeapon.currentCooldown -= dt;

    // ── Shooting ──────────────────────────────────────────────────────────
    if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        fireBullet();

    // ── Shop interaction (trigger once on entry) ───────────────────────────
    {
        bool inShop = (std::abs(m_playerPos.x - SHOP_X) < SHOP_HE + PLAYER_HCOL &&
                       std::abs(m_playerPos.y - SHOP_Y) < SHOP_HE + PLAYER_HCOL);
        if(inShop && !m_wasInShop)
        {
            m_playerWeapon.currentWeaponType = 1;
            m_playerWeapon.currentAmmo       = AK47_MAX_AMMO;
            m_playerWeapon.maxAmmo           = AK47_MAX_AMMO;
            m_playerWeapon.fireCooldown      = AK47_COOLDOWN;
        }
        m_wasInShop = inShop;
    }

    // ── Bullet movement ────────────────────────────────────────────────────
    for(auto& bd : m_bullets)
    {
        bd.pos.x += bd.dir.x * BULLET_SPEED * dt;
        bd.pos.y += bd.dir.y * BULLET_SPEED * dt;
        bd.shape.setPosition({bd.pos.x, bd.pos.y});
    }

    // ── Zombie AI + face-toward-player rotation + melee ───────────────────
    for(size_t i = 0; i < m_zombies.size(); ++i)
    {
        auto& z   = m_zombies[i];
        float zdx = m_playerPos.x - z.pos.x;
        float zdy = m_playerPos.y - z.pos.y;
        float zdist = std::sqrt(zdx * zdx + zdy * zdy);

        // Move
        if(zdist > 0.001f)
        {
            z.pos.x = std::max(ARENA_L + ZOMBIE_HCOL,
                      std::min(ARENA_R - ZOMBIE_HCOL,
                               z.pos.x + (zdx / zdist) * ZOMBIE_SPEED * dt));
            z.pos.y = std::max(ARENA_T + ZOMBIE_HCOL,
                      std::min(ARENA_B - ZOMBIE_HCOL,
                               z.pos.y + (zdy / zdist) * ZOMBIE_SPEED * dt));
        }

        // Sprite: position + rotation toward player
        if(z.sprite)
        {
            float faceAngle = std::atan2(zdy, zdx) + HALF_PI;
            z.sprite->setPosition({z.pos.x, z.pos.y});
            z.sprite->setRotation(sf::radians(faceAngle));
        }

        // Melee – distance after move update
        float ddx   = m_playerPos.x - z.pos.x;
        float ddy   = m_playerPos.y - z.pos.y;
        float dist2 = std::sqrt(ddx * ddx + ddy * ddy);

        if(dist2 < PLAYER_HCOL + ZOMBIE_HCOL + 2.f)
        {
            z.meleeCd -= dt;
            if(z.meleeCd <= 0.f)
            {
                z.meleeCd = 1.f / ZOMBIE_MELEE_RATE;
                m_playerHealth.current -= ZOMBIE_MELEE_DMG;
                if(m_playerHealth.current <= 0.f)
                {
                    m_playerHealth.current = 0.f;
                    m_gameOver = true;
                    return;
                }
            }
        }
        else
        {
            z.meleeCd = std::max(0.f, z.meleeCd - dt);
        }
    }

    // ── Bullet–zombie collisions ───────────────────────────────────────────
    std::vector<bool> bDead(m_bullets.size(), false);
    std::vector<bool> zDead(m_zombies.size(), false);

    for(size_t bi = 0; bi < m_bullets.size(); ++bi)
    {
        if(bDead[bi]) continue;
        auto& bp = m_bullets[bi].pos;

        // Cull out-of-arena
        if(bp.x < ARENA_L || bp.x > ARENA_R || bp.y < ARENA_T || bp.y > ARENA_B)
        {
            bDead[bi] = true;
            continue;
        }

        for(size_t zi = 0; zi < m_zombies.size(); ++zi)
        {
            if(zDead[zi]) continue;
            float dx = bp.x - m_zombies[zi].pos.x;
            float dy = bp.y - m_zombies[zi].pos.y;
            if(std::sqrt(dx * dx + dy * dy) < ZOMBIE_HCOL + BULLET_H)
            {
                m_zombies[zi].hp -= m_bullets[bi].damage;
                if(m_zombies[zi].hp <= 0.f)
                {
                    zDead[zi] = true;
                    --m_alive;
                    m_playerScore.points += 100;
                }
                bDead[bi] = true;
                break;
            }
        }
    }

    // Erase dead (reverse order preserves indices)
    for(int i = (int)m_zombies.size()-1; i >= 0; --i)
        if(zDead[i]) m_zombies.erase(m_zombies.begin()+i);
    for(int i = (int)m_bullets.size()-1; i >= 0; --i)
        if(bDead[i]) m_bullets.erase(m_bullets.begin()+i);

    // ── Round-end check ────────────────────────────────────────────────────
    m_alive = std::max(0, m_alive);
    if(m_alive == 0 && m_toSpawn == 0 && !m_betweenRounds)
    {
        m_betweenRounds = true;
        m_betweenTimer  = BETWEEN_ROUND_SECS;
    }

    // ── HUD strings ────────────────────────────────────────────────────────
    m_txtRound->setString("Round: " + std::to_string(m_round));
    m_txtScore->setString("Score: " + std::to_string(m_playerScore.points));

    if(m_playerWeapon.currentWeaponType == 0)
        m_txtAmmo->setString("Pistol  |  Ammo: INF");
    else
        m_txtAmmo->setString("AK47  |  Ammo: " +
            std::to_string(m_playerWeapon.currentAmmo) + " / " +
            std::to_string(m_playerWeapon.maxAmmo));
}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::onRender()
{
    auto& r = CE::Render::Get();

    // ── Floor (tile grid, shop tile replaces one slot) ─────────────────────
    for(auto& s : m_floorSprites)  r.AddToDraw(s);
    if(m_shopFloorSprite)           r.AddToDraw(*m_shopFloorSprite);
    if(m_weaponIconSprite)          r.AddToDraw(*m_weaponIconSprite);

    // ── Border walls ──────────────────────────────────────────────────────
    for(auto& w : m_walls)         r.AddToDraw(w);

    // ── Bullets ───────────────────────────────────────────────────────────
    for(auto& bd : m_bullets)      r.AddToDraw(bd.shape);

    // ── Zombies ───────────────────────────────────────────────────────────
    for(auto& z : m_zombies)
        if(z.sprite) r.AddToDraw(*z.sprite);

    // ── Player ────────────────────────────────────────────────────────────
    if(m_playerSprite)             r.AddToDraw(*m_playerSprite);

    // ── HUD ───────────────────────────────────────────────────────────────
    if(m_txtRound)   r.AddToDraw(*m_txtRound);
    if(m_txtScore)   r.AddToDraw(*m_txtScore);
    if(m_txtAmmo)    r.AddToDraw(*m_txtAmmo);
    if(m_txtShopHint)r.AddToDraw(*m_txtShopHint);

    // ── Overlays ──────────────────────────────────────────────────────────
    if(m_betweenRounds && m_txtBetween)  r.AddToDraw(*m_txtBetween);
    if(m_gameOver      && m_txtGameOver) r.AddToDraw(*m_txtGameOver);
}

} // namespace IVJ
