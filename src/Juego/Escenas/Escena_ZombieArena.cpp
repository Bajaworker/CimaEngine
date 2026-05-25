#include "Escena_ZombieArena.hpp"
#include <Motor/Primitivos/GestorAssets.hpp>
#include <Motor/Render/Render.hpp>
#include <string>
#include <cmath>
#include <cstdlib>
#include <algorithm>

namespace IVJ
{

// ─────────────────────────────────────────────────────────────────────────────
Escena_ZombieArena::Escena_ZombieArena() : CE::Escena{} {}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::onInit()
{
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
void Escena_ZombieArena::buildArena()
{
    m_zombies.clear();
    m_meleeCd.clear();
    m_bullets.clear();
    m_walls.clear();

    m_round         = 1;
    m_zombieHpMax   = 100.f;
    m_toSpawn       = 0;
    m_alive         = 0;
    m_spawnTimer    = 0.f;
    m_betweenTimer  = 0.f;
    m_betweenRounds = false;
    m_gameOver      = false;
    m_wasInShop     = false;

    // Walls – centered rectangles (Rectangulo origin = half-size)
    float arenaW = ARENA_R - ARENA_L;          // 1020
    float arenaH = ARENA_B - ARENA_T;          // 610
    float wallFullW = arenaW + WALL_THICK * 2.f;

    auto addWall = [&](float cx, float cy, float w, float h)
    {
        auto wall = std::make_shared<Rectangulo>(w, h,
            sf::Color(70, 70, 70), sf::Color(50, 50, 50));
        wall->setPosicion(cx, cy);
        wall->onUpdate(0.f);
        m_walls.push_back(wall);
    };

    // Top
    addWall(ARENA_L + arenaW * 0.5f,  ARENA_T - WALL_THICK * 0.5f, wallFullW, WALL_THICK);
    // Bottom
    addWall(ARENA_L + arenaW * 0.5f,  ARENA_B + WALL_THICK * 0.5f, wallFullW, WALL_THICK);
    // Left
    addWall(ARENA_L - WALL_THICK * 0.5f, ARENA_T + arenaH * 0.5f,  WALL_THICK, arenaH);
    // Right
    addWall(ARENA_R + WALL_THICK * 0.5f, ARENA_T + arenaH * 0.5f,  WALL_THICK, arenaH);

    // Shop square – cyan, centered at (SHOP_X, SHOP_Y)
    m_shop = std::make_shared<Rectangulo>(SHOP_W, SHOP_H, sf::Color::Cyan, sf::Color::Blue);
    m_shop->setPosicion(SHOP_X, SHOP_Y);
    m_shop->onUpdate(0.f);
}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::buildPlayer()
{
    float cx = (ARENA_L + ARENA_R) * 0.5f;
    float cy = (ARENA_T + ARENA_B) * 0.5f;

    m_player = std::make_shared<Circulo>(PLAYER_RADIUS, sf::Color::Blue, sf::Color::White);
    m_player->setPosicion(cx, cy);
    m_player->onUpdate(0.f);
    m_player->getStats()->hp     = 100;
    m_player->getStats()->hp_max = 100;

    auto hc = std::make_shared<HealthComponent>();
    hc->current = hc->max = 100.f;
    m_player->addComponente(hc);

    auto wc = std::make_shared<WeaponComponent>();
    wc->currentWeaponType = 0;   // Pistol
    wc->currentAmmo       = -1;  // infinite
    wc->maxAmmo           = -1;
    wc->fireCooldown      = PISTOL_COOLDOWN;
    wc->currentCooldown   = 0.f;
    m_player->addComponente(wc);

    m_player->addComponente(std::make_shared<ScoreComponent>());
    m_player->addComponente(std::make_shared<PlayerTag>());
}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::buildUI()
{
    auto& font     = CE::GestorAssets::Get().getFont("default_font");
    const unsigned uiSz  = 20u;
    const unsigned midSz = 30u;
    const unsigned goSz  = 38u;

    m_txtRound    = std::make_unique<sf::Text>(font, "Round: 1",         uiSz);
    m_txtScore    = std::make_unique<sf::Text>(font, "Score: 0",         uiSz);
    m_txtAmmo     = std::make_unique<sf::Text>(font, "Pistol  |  INF",   uiSz);
    m_txtBetween  = std::make_unique<sf::Text>(font, "",                  midSz);
    m_txtGameOver = std::make_unique<sf::Text>(font, "GAME OVER  -  Press R to restart", goSz);
    m_txtShopHint = std::make_unique<sf::Text>(font, "AK47 SHOP",        14u);

    m_txtRound->setFillColor(sf::Color::Red);
    m_txtScore->setFillColor(sf::Color::White);
    m_txtAmmo->setFillColor(sf::Color::White);
    m_txtBetween->setFillColor(sf::Color::Yellow);
    m_txtGameOver->setFillColor(sf::Color::Red);
    m_txtShopHint->setFillColor(sf::Color::Cyan);

    float uiY = ARENA_B + WALL_THICK + 6.f;
    m_txtRound->setPosition(sf::Vector2f{ ARENA_L,          uiY });
    m_txtScore->setPosition(sf::Vector2f{ ARENA_L + 210.f,  uiY });
    m_txtAmmo ->setPosition(sf::Vector2f{ ARENA_L + 440.f,  uiY });

    // "Next round in Xs" banner – left-aligned near centre
    m_txtBetween->setPosition(sf::Vector2f{
        (ARENA_L + ARENA_R) * 0.5f - 200.f,
        (ARENA_T + ARENA_B) * 0.5f - 20.f });

    // Shop hint above the cyan square
    m_txtShopHint->setPosition(sf::Vector2f{ SHOP_X - SHOP_W * 0.5f, SHOP_Y - SHOP_H * 0.5f - 20.f });

    // Game-over centred on arena
    auto goBounds = m_txtGameOver->getLocalBounds();
    m_txtGameOver->setOrigin(sf::Vector2f{
        goBounds.position.x + goBounds.size.x * 0.5f,
        goBounds.position.y + goBounds.size.y * 0.5f });
    m_txtGameOver->setPosition(sf::Vector2f{
        (ARENA_L + ARENA_R) * 0.5f,
        (ARENA_T + ARENA_B) * 0.5f });
}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::startNextRound()
{
    m_zombies.clear();
    m_meleeCd.clear();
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

    const float IL = ARENA_L + ZOMBIE_RADIUS + 2.f;
    const float IR = ARENA_R - ZOMBIE_RADIUS - 2.f;
    const float IT = ARENA_T + ZOMBIE_RADIUS + 2.f;
    const float IB = ARENA_B - ZOMBIE_RADIUS - 2.f;

    float px, py;
    switch(std::rand() % 4)
    {
        case 0:  px = IL + (float)(std::rand() % (int)(IR - IL)); py = IT; break;
        case 1:  px = IL + (float)(std::rand() % (int)(IR - IL)); py = IB; break;
        case 2:  px = IL; py = IT + (float)(std::rand() % (int)(IB - IT)); break;
        default: px = IR; py = IT + (float)(std::rand() % (int)(IB - IT)); break;
    }

    auto z = std::make_shared<Circulo>(ZOMBIE_RADIUS, sf::Color::Green, sf::Color::Black);
    z->setPosicion(px, py);
    z->onUpdate(0.f);
    z->getStats()->hp     = static_cast<uint8_t>(std::min(m_zombieHpMax, 255.f));
    z->getStats()->hp_max = z->getStats()->hp;

    auto zhc = std::make_shared<HealthComponent>();
    zhc->current = zhc->max = m_zombieHpMax;
    z->addComponente(zhc);
    z->addComponente(std::make_shared<ZombieTag>());

    m_zombies.push_back(z);
    m_meleeCd.push_back(0.f);
    --m_toSpawn;
    ++m_alive;
}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::fireBullet()
{
    auto* wc = m_player->getComponente<WeaponComponent>();
    if(!wc || wc->currentCooldown > 0.f) return;

    // AK47 out of ammo → revert to pistol
    if(wc->currentWeaponType == 1 && wc->currentAmmo <= 0)
    {
        wc->currentWeaponType = 0;
        wc->currentAmmo       = -1;
        wc->maxAmmo           = -1;
        wc->fireCooldown      = PISTOL_COOLDOWN;
        wc->currentCooldown   = PISTOL_COOLDOWN;
        return;
    }

    if(wc->currentWeaponType == 1) --wc->currentAmmo;
    wc->currentCooldown = wc->fireCooldown;

    auto& win = CE::Render::Get().GetVentana();
    auto  mpos = sf::Mouse::getPosition(win);
    float px  = m_player->getTransformada()->posicion.x;
    float py  = m_player->getTransformada()->posicion.y;
    float dx  = (float)mpos.x - px;
    float dy  = (float)mpos.y - py;
    float len = std::sqrt(dx * dx + dy * dy);
    if(len < 0.001f) return;

    CE::Vector2D dir{ dx / len, dy / len };
    float damage = (wc->currentWeaponType == 1) ? AK47_DAMAGE : PISTOL_DAMAGE;

    auto bullet = std::make_shared<Rectangulo>(BULLET_W, BULLET_H,
        sf::Color::Yellow, sf::Color::Yellow);
    bullet->setPosicion(px + dir.x * (PLAYER_RADIUS + 2.f),
                        py + dir.y * (PLAYER_RADIUS + 2.f));
    bullet->onUpdate(0.f);
    bullet->addComponente(std::make_shared<BulletTag>());

    m_bullets.push_back({ bullet, dir, damage });
}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::onUpdate(float dt)
{
    // ── Game-over screen ───────────────────────────────────────────────────
    if(m_gameOver)
    {
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::R))
        {
            m_initialized = false;
            m_player.reset();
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

    // ── Spawning ───────────────────────────────────────────────────────────
    if(m_toSpawn > 0)
    {
        m_spawnTimer -= dt;
        if(m_spawnTimer <= 0.f)
        {
            spawnZombie();
            m_spawnTimer = SPAWN_INTERVAL;
        }
    }

    // ── Player movement (direct polling for simultaneous keys) ────────────
    float vx = 0.f, vy = 0.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W)) vy -= 1.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S)) vy += 1.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A)) vx -= 1.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D)) vx += 1.f;
    float vlen = std::sqrt(vx * vx + vy * vy);
    if(vlen > 0.f) { vx /= vlen; vy /= vlen; }

    auto& pTr  = *m_player->getTransformada();
    float newPx = std::max(ARENA_L + PLAYER_RADIUS,
                  std::min(ARENA_R - PLAYER_RADIUS, pTr.posicion.x + vx * PLAYER_SPEED * dt));
    float newPy = std::max(ARENA_T + PLAYER_RADIUS,
                  std::min(ARENA_B - PLAYER_RADIUS, pTr.posicion.y + vy * PLAYER_SPEED * dt));
    m_player->setPosicion(newPx, newPy);
    m_player->onUpdate(dt);

    // ── Weapon cooldown ────────────────────────────────────────────────────
    auto* wc = m_player->getComponente<WeaponComponent>();
    if(wc && wc->currentCooldown > 0.f)
        wc->currentCooldown -= dt;

    // ── Shooting (LMB held – each weapon type respects its own cooldown) ──
    if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        fireBullet();

    // ── Shop interaction (trigger once on entry) ───────────────────────────
    {
        float px2 = m_player->getTransformada()->posicion.x;
        float py2 = m_player->getTransformada()->posicion.y;
        bool inShop = (px2 + PLAYER_RADIUS > SHOP_X - SHOP_W * 0.5f &&
                       px2 - PLAYER_RADIUS < SHOP_X + SHOP_W * 0.5f &&
                       py2 + PLAYER_RADIUS > SHOP_Y - SHOP_H * 0.5f &&
                       py2 - PLAYER_RADIUS < SHOP_Y + SHOP_H * 0.5f);
        if(inShop && !m_wasInShop && wc)
        {
            wc->currentWeaponType = 1;
            wc->currentAmmo       = AK47_MAX_AMMO;
            wc->maxAmmo           = AK47_MAX_AMMO;
            wc->fireCooldown      = AK47_COOLDOWN;
        }
        m_wasInShop = inShop;
    }

    // ── Bullet movement ────────────────────────────────────────────────────
    for(auto& bd : m_bullets)
    {
        auto& bPos = bd.shape->getTransformada()->posicion;
        bd.shape->setPosicion(bPos.x + bd.dir.x * BULLET_SPEED * dt,
                              bPos.y + bd.dir.y * BULLET_SPEED * dt);
        bd.shape->onUpdate(dt);
    }

    // ── Zombie AI + melee ──────────────────────────────────────────────────
    float ppx = m_player->getTransformada()->posicion.x;
    float ppy = m_player->getTransformada()->posicion.y;
    auto* phc = m_player->getComponente<HealthComponent>();

    for(size_t i = 0; i < m_zombies.size(); ++i)
    {
        auto& z    = m_zombies[i];
        auto& zPos = z->getTransformada()->posicion;
        float zdx  = ppx - zPos.x;
        float zdy  = ppy - zPos.y;
        float zdist = std::sqrt(zdx * zdx + zdy * zdy);

        if(zdist > 0.001f)
        {
            float nzx = std::max(ARENA_L + ZOMBIE_RADIUS,
                        std::min(ARENA_R - ZOMBIE_RADIUS, zPos.x + (zdx / zdist) * ZOMBIE_SPEED * dt));
            float nzy = std::max(ARENA_T + ZOMBIE_RADIUS,
                        std::min(ARENA_B - ZOMBIE_RADIUS, zPos.y + (zdy / zdist) * ZOMBIE_SPEED * dt));
            z->setPosicion(nzx, nzy);
        }
        z->onUpdate(dt);

        // Overlap with player → melee
        float ddx   = ppx - z->getTransformada()->posicion.x;
        float ddy   = ppy - z->getTransformada()->posicion.y;
        float dist2 = std::sqrt(ddx * ddx + ddy * ddy);

        if(dist2 < PLAYER_RADIUS + ZOMBIE_RADIUS + 2.f)
        {
            m_meleeCd[i] -= dt;
            if(m_meleeCd[i] <= 0.f)
            {
                m_meleeCd[i] = 1.f / ZOMBIE_MELEE_RATE;
                if(phc)
                {
                    phc->current -= ZOMBIE_MELEE_DMG;
                    m_player->getStats()->hp =
                        static_cast<uint8_t>(std::max(0.f, phc->current));
                    if(phc->current <= 0.f)
                    {
                        m_gameOver = true;
                        return;
                    }
                }
            }
        }
        else
        {
            m_meleeCd[i] = std::max(0.f, m_meleeCd[i] - dt);
        }
    }

    // ── Bullet–zombie collisions ───────────────────────────────────────────
    auto* scoreComp = m_player->getComponente<ScoreComponent>();
    std::vector<bool> bDead(m_bullets.size(), false);
    std::vector<bool> zDead(m_zombies.size(), false);

    for(size_t bi = 0; bi < m_bullets.size(); ++bi)
    {
        if(bDead[bi]) continue;
        auto& bPos = m_bullets[bi].shape->getTransformada()->posicion;

        // Cull bullets that leave the arena
        if(bPos.x < ARENA_L || bPos.x > ARENA_R ||
           bPos.y < ARENA_T || bPos.y > ARENA_B)
        {
            bDead[bi] = true;
            continue;
        }

        for(size_t zi = 0; zi < m_zombies.size(); ++zi)
        {
            if(zDead[zi]) continue;
            auto& zPos = m_zombies[zi]->getTransformada()->posicion;
            float dx  = bPos.x - zPos.x;
            float dy  = bPos.y - zPos.y;
            if(std::sqrt(dx * dx + dy * dy) < ZOMBIE_RADIUS + BULLET_H)
            {
                auto* zhc = m_zombies[zi]->getComponente<HealthComponent>();
                if(zhc)
                {
                    zhc->current -= m_bullets[bi].damage;
                    m_zombies[zi]->getStats()->hp =
                        static_cast<uint8_t>(std::max(0.f, zhc->current));
                    if(zhc->current <= 0.f)
                    {
                        zDead[zi] = true;
                        --m_alive;
                        if(scoreComp) scoreComp->points += 100;
                    }
                }
                bDead[bi] = true;
                break;
            }
        }
    }

    // Erase dead entities (reverse-order to preserve indices)
    for(int i = (int)m_zombies.size() - 1; i >= 0; --i)
        if(zDead[i]) { m_zombies.erase(m_zombies.begin()+i); m_meleeCd.erase(m_meleeCd.begin()+i); }
    for(int i = (int)m_bullets.size() - 1; i >= 0; --i)
        if(bDead[i]) m_bullets.erase(m_bullets.begin()+i);

    // ── Round-end check ────────────────────────────────────────────────────
    m_alive = std::max(0, m_alive);
    if(m_alive == 0 && m_toSpawn == 0 && !m_betweenRounds)
    {
        m_betweenRounds = true;
        m_betweenTimer  = BETWEEN_ROUND_SECS;
    }

    // ── UI string updates ──────────────────────────────────────────────────
    m_txtRound->setString("Round: " + std::to_string(m_round));
    if(scoreComp)
        m_txtScore->setString("Score: " + std::to_string(scoreComp->points));
    if(wc)
    {
        if(wc->currentWeaponType == 0)
            m_txtAmmo->setString("Pistol  |  Ammo: INF");
        else
            m_txtAmmo->setString("AK47  |  Ammo: " +
                std::to_string(wc->currentAmmo) + " / " +
                std::to_string(wc->maxAmmo));
    }
}

// ─────────────────────────────────────────────────────────────────────────────
void Escena_ZombieArena::onRender()
{
    auto& r = CE::Render::Get();

    // Arena geometry
    for(auto& w : m_walls) r.AddToDraw(*w);
    r.AddToDraw(*m_shop);
    if(m_txtShopHint) r.AddToDraw(*m_txtShopHint);

    // Game entities (bullets behind zombies, zombies behind player)
    for(auto& bd : m_bullets) r.AddToDraw(*bd.shape);
    for(auto& z  : m_zombies) r.AddToDraw(*z);
    if(m_player) r.AddToDraw(*m_player);

    // HUD (bottom-left, always on top)
    if(m_txtRound)   r.AddToDraw(*m_txtRound);
    if(m_txtScore)   r.AddToDraw(*m_txtScore);
    if(m_txtAmmo)    r.AddToDraw(*m_txtAmmo);

    // Overlays
    if(m_betweenRounds && m_txtBetween)  r.AddToDraw(*m_txtBetween);
    if(m_gameOver      && m_txtGameOver) r.AddToDraw(*m_txtGameOver);
}

} // namespace IVJ
