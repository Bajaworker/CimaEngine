# CimaEngine3v — Context for Claude

## Directives
- No explanations, no preamble. Emit only code/diffs.
- Never modify anything under `src/Motor/`. It is the sealed engine layer.
- New components → `src/Juego/Componentes/IJComponentes.hpp/.cpp`, inheriting `CE::IComponentes`.
- New systems → free functions in `src/Juego/Sistemas/Sistemas.hpp/.cpp`.
- All new types use plain C++17 data structs (no virtuals unless needed).
- `src/Juego/objetos/` holds concrete `IVJ::Entidad` subclasses.
- `src/Juego/Escenas/` holds concrete `CE::Escena` subclasses.

---

## Build

```bash
# From repo root — configure (once)
cd build
cmake -G "MinGW Makefiles" .. -DCMAKE_BUILD_TYPE=Debug

# Build
cmake --build . --target CimaEngine3v -- -j 8
```

Binary output: `bin/Debug/CimaEngine3v.exe`  
Assets macro: `ASSETS` → absolute path to `assets/`  
Debug macro: `DEBUG=1` in Debug builds.

Dependencies fetched automatically by CMake:
- **SFML 3.0.x** — `SFML::System SFML::Window SFML::Graphics SFML::Audio`
- **ImGui v1.91.9b-docking** — via imgui-sfml
- **ImGui-SFML v3.0** — `ImGui-SFML::ImGui-SFML`

Compiler flags (MinGW/GCC Debug): `-ggdb -Wall -Wextra`  
Standard: `cxx_std_17`

---

## Project Map

```
CimaEngine3v/
├── CMakeLists.txt              root build (SFML + ImGui fetch, cxx_std_17)
├── assets/                     runtime assets (textures, fonts, shaders, tilemaps)
├── bin/Debug|Release/          compiled binaries
├── build/                      cmake build dir (in .gitignore)
├── documentacion/              Doxygen output
└── src/
    ├── Main/                   main() entry point
    ├── Motor/                  ── ENGINE (READ-ONLY) ──────────────────────────
    │   ├── Motor.hpp/.cpp      CE::Motor — main loop orchestrator
    │   ├── App/
    │   │   └── ALayer.hpp      CE::GameLayer — abstract game layer base
    │   ├── Componentes/
    │   │   └── IComponentes.hpp  engine component hierarchy (see below)
    │   ├── Inputs/
    │   │   ├── Botones.hpp     CE::Botones — key→action mapping
    │   │   └── InputBuffer.hpp CE::InputBuffer — circular FIFO (capacity 32)
    │   ├── Primitivos/
    │   │   ├── Objetos.hpp     CE::Objeto — ECS entity base (Drawable+Transformable)
    │   │   ├── CEPool.hpp      CE::Pool — shared_ptr<Objeto> container
    │   │   ├── Escena.hpp      CE::Escena — abstract scene base
    │   │   ├── GestorAssets.hpp
    │   │   └── GestorEscenas.hpp
    │   ├── Render/
    │   │   └── Render.hpp/.cpp
    │   ├── Utils/
    │   │   ├── Utils.hpp       CE::MotorConfig struct
    │   │   ├── Vector2D.hpp/.cpp
    │   │   └── Lerp.hpp/.cpp
    │   ├── Camaras/
    │   │   ├── Camaras.hpp/.cpp
    │   │   └── CamarasGestor.hpp/.cpp
    │   └── GUI/                ImGui docking layers (GDock, GLogger, GPropiedades…)
    └── Juego/                  ── GAME (editable) ─────────────────────────────
        ├── Juego.hpp/.cpp      IVJ::Juego : CE::GameLayer (concrete layer)
        ├── Componentes/
        │   └── IJComponentes.hpp/.cpp  IVJ game components (see below)
        ├── Sistemas/
        │   └── Sistemas.hpp/.cpp       IVJ free-function systems (see below)
        ├── Escenas/            concrete CE::Escena subclasses
        │   ├── Escena_Menu, Escena_Prueba, Escena_SS, Escena_Viborita
        ├── Figuras/
        │   └── Figuras.hpp/.cpp  primitive shapes (Rectangulo, etc.)
        ├── Maquinas/
        │   └── FSM.hpp/.cpp    IVJ::FSM finite-state machine
        └── objetos/            concrete IVJ::Entidad subclasses
            ├── Entidad.hpp/.cpp         IVJ::Entidad : CE::Objeto (+ optional FSM)
            ├── Jugador / jugador.hpp
            ├── Zombie, Pared, Puerta, Spawner, TileMap, GameManager…
```

---

## Engine API

### CE::MotorConfig  (`src/Motor/Utils/Utils.hpp`)
```cpp
struct MotorConfig { unsigned vW, vH; std::string titulo; float motor_dt; };
```

### CE::Motor  (`src/Motor/Motor.hpp`)
```cpp
Motor(const MotorConfig&, std::unique_ptr<GameLayer>);
int OnRun();   // starts game loop
```
Loop order per frame: `OnEventFrame()` → `OnUpdateFrame(dt)` → `OnRenderFrame()`

### CE::GameLayer  (`src/Motor/App/ALayer.hpp`)  — abstract base for `IVJ::Juego`
```cpp
virtual void OnInit();
virtual bool EstaCorriendo();           // returns !termino
virtual void OnInputs(std::optional<sf::Event>&) = 0;  // event-driven
virtual void OnInputs(InputBuffer&)             = 0;  // buffered
virtual void OnInputs()                         = 0;  // continuous (held keys)
virtual void OnUpdate(float dt)                 = 0;  // dt = seconds
virtual void OnRender();
protected: bool termino;
```

### CE::Objeto  (`src/Motor/Primitivos/Objetos.hpp`)  — entity base
```cpp
Objeto& addComponente(shared_ptr<IComponentes>);
template<T> Objeto& copyComponente(const T*);
template<T> T* getComponente() const;     // RTTI lookup, nullptr if absent
template<T> bool tieneComponente() const;
shared_ptr<INombre>&    getNombre();
shared_ptr<ITransform>& getTransformada();
shared_ptr<IStats>&     getStats();
bool estaVivo() const;                    // stats->hp > 0
virtual void onUpdate(float dt) = 0;
static int getNumObjetos();
```

### CE::Escena  (`src/Motor/Primitivos/Escena.hpp`)  — abstract scene
```cpp
virtual void onInit()  = 0;
virtual void onFinal() = 0;
virtual void onUpdate(float dt) = 0;
virtual void onInputs(const CE::Botones&) = 0;
virtual void onRender() = 0;
void registrarBotones(sf::Keyboard::Scancode, const std::string& accion);
Pool& getPool();                           // Pool objetos{100}
vector<IVJ::TileMap>& getTileMapsLayers();
virtual shared_ptr<IVJ::Entidad> getJugador();
```

### CE::InputBuffer  (`src/Motor/Inputs/InputBuffer.hpp`)
```cpp
InputBuffer(int size);     // Motor uses size=32
void pushData(optional<sf::Event>&);
optional<sf::Event>& popData();
void clearData();
bool estaVacio() const;
```

### CE::Botones  (`src/Motor/Inputs/Botones.hpp`)
```cpp
enum class TipoAccion { OnPress, OnRelease, None };
Botones(const string& nombre, TipoAccion, sf::Keyboard::Scancode);
```

### CE::Pool  (`src/Motor/Primitivos/CEPool.hpp`)
```cpp
Pool(int size);
void agregarPool(shared_ptr<Objeto>);
shared_ptr<Objeto>& operator[](size_t);
vector<shared_ptr<Objeto>>& getPool();
void borrarPool();
```

---

## Engine Components  (`CE` namespace, `IComponentes.hpp`)

| Class | Key fields |
|-------|-----------|
| `IComponentes` | virtual destructor base |
| `INombre` | `string nombre` |
| `ITransform` | `Vector2D posicion, pos_prev, velocidad; float angulo` |
| `IStats` | `uint8_t hp, hp_max, str, def, agi` |
| `ITimer` | `int frame_actual; float frac_actual` |
| `ISprite` | `sf::Sprite m_sprite; int width, height; float escala` |
| `ITexto` | `sf::Text m_texto` |
| `IShader` | `sf::Shader m_shader; map<string,pair<ShaderVars,void*>> m_vars` |
| `IControl` | `bool arr,abj,izq,der,run,jmp,acc,sacc` + `setActivo/isActivo` |
| `IBoundingBox` | `Vector2D tam, mitad` |
| `IRespawn` | `int timer_actual,timer_maximo,num_objetos,curr_spawn,max_spawn; Entidad* prefab` |
| `IPaths` | `vector<Vector2D> puntos; int offset,id_curva,frame_total_curva,frame_actual_curva` |

---

## Game Components  (`IVJ` namespace, `IJComponentes.hpp`)

New game components must inherit `CE::IComponentes` and live here.

Existing:
- `ICTimer` — `int curr_frame, max_frame`
- `ICParte` — snake-body segment; `Cola<Vector2D> historial`, `shared_ptr<Rectangulo> parte`, `ICTimer timer`
- `ICPartesCuerpo` — `vector<shared_ptr<ICParte>> partes`
- `IMaquinaEstado` — wraps `shared_ptr<FSM>`
- `IRayo` — raycasting line; refs `Vector2D& lp1`, `float& dir`, `float magnitud`
- `IInteractuable` (abstract) — `virtual void onInteractuar(CE::Objeto&)` + `bool interactuado`
- `IIndicador : IInteractuable` — sprite+shader indicator above entity
- `IDialogo : IInteractuable` — wstring dialog box
- `IGirar` — `float angulo, radio, velocidad_horizontal, tiempo_acumulado`
- `IMovimientoVertical` — `float velocidad, rango, vel_horizontal, tiempo_acumulado`
- `IMovimientoOnda` — `float velocidad, amplitud, frecuencia, vel_horizontal, tiempo_acumulado`

Stub components (bodies empty, add fields as needed):
`TransformComponent`, `VelocityComponent`, `InpuntComponent`, `PlayerStateComponent`,
`SpriteAnimatorComponent`, `HealthComponent`, `InventoryComponent`, `ZombieBehaviorComponent`,
`DamageValueComponent`, `SpawnerComponent`, `ScoreComponent`, `ColliderComponent`,
`InteractionComponent`, `SpriteComponent`, `RoundComponent`, `TimerComponent`

---

## Game Systems  (`IVJ` namespace, `Sistemas.hpp`)

Systems are **free functions** operating on `CE::Objeto&` or `vector<shared_ptr<CE::Objeto>>`.

Engine-provided helpers (implemented):
```cpp
void SistemaControl(CE::Objeto& ente, float dt);
void SistemaMover(const vector<shared_ptr<CE::Objeto>>&, float dt);
void SistemaMover(const shared_ptr<CE::Objeto>&, float dt);
bool SistemaColAABB(CE::Objeto& A, CE::Objeto& B, bool resolucion=false);
bool SistemaColAABBMid(CE::Objeto& A, CE::Objeto& B, bool resolucion=false);
void SistemaGirar(CE::Objeto& ente, float dt);
void SistemaMovimientoVertical(CE::Objeto& ente, float dt);
void SistemaMovimientoOnda(CE::Objeto& ente, float dt);
void SistemaSpawn(CE::Pool& spawns);
void SistemaPaths(vector<shared_ptr<CE::Objeto>>& obj);
bool checkRayoHit(CE::Objeto& npc, CE::Vector2D& p1, CE::Vector2D& p2);
void SistemaDialogos(IVJ::IDialogo* dialogo, CE::Objeto& obj);
bool revisarDistanciaInteraccion(CE::Objeto& jugador, CE::Objeto& npc, float distancia_maxima);
void pintarLinea(CE::Vector2D& p1, CE::Vector2D& p2, const sf::Color& color);
```

Game-specific systems (declare/implement here):
```cpp
void InputSystem(CE::Objeto& jugador);
void MovementSystem(vector<shared_ptr<CE::Objeto>>& entidades, float dt);
void ZombieAISystem(vector<shared_ptr<CE::Objeto>>& entidades, CE::Objeto jugador);
void HitscanSystem(vector<shared_ptr<CE::Objeto>>& entidades, CE::Objeto jugador);
bool CoallisionSystem(CE::Objeto& A, CE::Objeto& B);
void DamageSystem(vector<shared_ptr<CE::Objeto>>& entidades, CE::Objeto& gameManager);
void ScoreManagerSystem(CE::Objeto& jugador, int puntos);
void SpriteAnimatorSystem(vector<shared_ptr<CE::Objeto>>& entidades, float dt);
void RoundSystem(CE::Objeto& gameManager, float dt);
void SpawnerSystem(vector<shared_ptr<CE::Objeto>>& entidades, CE::Objeto& gameManager, float dt);
void UIsystem(CE::Objeto& jugador, CE::Objeto& gameManager);
```

---

## IVJ::Entidad  (`src/Juego/objetos/Entidad.hpp`)
```cpp
class Entidad : public CE::Objeto {
    void onUpdate(float dt) override;
    void draw(sf::RenderTarget&, sf::RenderStates) const override;
    void setFSM(const shared_ptr<FSM>&);
    void inputFSM();
};
```
Subclass `Entidad` for all concrete game objects (Jugador, Zombie, Pared, …).

---

## Namespaces
- `CE` — engine layer (sealed)
- `IVJ` — game layer (editable)

## Strict Rules
1. `src/Motor/` is read-only. Do not edit, move, or delete any file inside it.
2. Game components extend `CE::IComponentes` in `src/Juego/Componentes/IJComponentes.hpp/.cpp`.
3. Game logic is free functions in `src/Juego/Sistemas/Sistemas.hpp/.cpp`.
4. Concrete entities subclass `IVJ::Entidad` in `src/Juego/objetos/`.
5. Concrete scenes subclass `CE::Escena` in `src/Juego/Escenas/`.
6. Components are plain data structs (C++17); avoid unnecessary virtual hierarchies.
7. Use `shared_ptr<CE::Objeto>` for pool-managed entities; raw pointers only for non-owning refs.
