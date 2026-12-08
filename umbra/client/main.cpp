#include <SDL.h>

#include <cstdio>

#include "client/camera.h"
#include "client/inventory_ui.h"
#include "engine/gl_loader.h"
#include "game/inventory.h"
#include "game/player.h"
#include "render/hud_renderer.h"
#include "render/palette.h"
#include "render/terrain_renderer.h"
#include "world/chunk_manager.h"
#include "world/world_gen.h"

int main(int, char**) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    SDL_Window* window = SDL_CreateWindow("Umbra Line", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          1280, 720,
                                          SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!window) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_GLContext context = SDL_GL_CreateContext(window);
    if (!context) {
        SDL_Log("OpenGL 3.3 context creation failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    SDL_GL_SetSwapInterval(1);  // vsync

    if (!gl::load()) {
        SDL_Log("Could not load required OpenGL functions.");
        return 1;
    }
    SDL_Log("OpenGL %s | %s", reinterpret_cast<const char*>(glGetString(GL_VERSION)),
            reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

    int exitCode = 0;
    {
        TerrainRenderer terrainRenderer;
        HudRenderer hud;
        WorldGen world;                 // must outlive the chunk manager
        ChunkManager chunks(world);
        if (!terrainRenderer.init() || !hud.init()) {
            exitCode = 1;
        } else {
            Camera camera;
            Player player;
            Inventory inventory;
            player.pos = glm::vec3(0.0f, world.height(0.0f, 0.0f), 0.0f);  // spawn in the twilight band
            chunks.update(player.pos, 1000);                                // load the whole start area at once

            bool running = true;
            bool inventoryOpen = false;
            bool freeMouse = false;  // Tab: release the cursor without opening the inventory
            auto updateMouseMode = [&] {
                SDL_SetRelativeMouseMode((!inventoryOpen && !freeMouse) ? SDL_TRUE : SDL_FALSE);
            };
            updateMouseMode();

            const double freq = static_cast<double>(SDL_GetPerformanceFrequency());
            Uint64 prev = SDL_GetPerformanceCounter();
            double fpsTimer = 0.0;
            int frames = 0;
            int lastW = 0, lastH = 0;
            int debugGiveCounter = 0;

            while (running) {
                const Uint64 now = SDL_GetPerformanceCounter();
                float dt = static_cast<float>(static_cast<double>(now - prev) / freq);
                prev = now;
                if (dt > 0.1f) dt = 0.1f;

                // --- Events ------------------------------------------------
                float mouseDx = 0.0f, mouseDy = 0.0f;
                SDL_Event e;
                while (SDL_PollEvent(&e)) {
                    switch (e.type) {
                        case SDL_QUIT:
                            running = false;
                            break;
                        case SDL_KEYDOWN: {
                            if (e.key.repeat) break;
                            const SDL_Scancode sc = e.key.keysym.scancode;
                            if (sc == SDL_SCANCODE_ESCAPE) {
                                if (inventoryOpen) {
                                    inventoryOpen = false;
                                    updateMouseMode();
                                } else {
                                    running = false;
                                }
                            } else if (sc == SDL_SCANCODE_E) {
                                inventoryOpen = !inventoryOpen;
                                updateMouseMode();
                            } else if (sc == SDL_SCANCODE_TAB) {
                                freeMouse = !freeMouse;
                                updateMouseMode();
                            } else if (sc == SDL_SCANCODE_U) {  // DEBUG: upgrade inventory tier
                                inventory.upgrade();
                            } else if (sc == SDL_SCANCODE_G) {  // DEBUG: give a test stack
                                inventory.add(static_cast<uint16_t>(1 + (debugGiveCounter++ % 7)), 20);
                            } else if (sc == SDL_SCANCODE_F1 || sc == SDL_SCANCODE_F2 || sc == SDL_SCANCODE_F3) {
                                // DEBUG: jump to the sun side / twilight / dark side
                                player.pos.z = sc == SDL_SCANCODE_F1 ? -450.0f : (sc == SDL_SCANCODE_F2 ? 0.0f : 450.0f);
                                player.pos.y = world.height(player.pos.x, player.pos.z) + 0.1f;
                            }
                            break;
                        }
                        case SDL_MOUSEMOTION:
                            if (!inventoryOpen && !freeMouse) {
                                mouseDx += static_cast<float>(e.motion.xrel);
                                mouseDy += static_cast<float>(e.motion.yrel);
                            }
                            break;
                        default:
                            break;
                    }
                }
                camera.look(mouseDx, mouseDy);

                // --- Player ------------------------------------------------
                PlayerInput input;
                if (!inventoryOpen) {
                    const Uint8* keys = SDL_GetKeyboardState(nullptr);
                    input.move.y = (keys[SDL_SCANCODE_W] ? 1.0f : 0.0f) - (keys[SDL_SCANCODE_S] ? 1.0f : 0.0f);
                    input.move.x = (keys[SDL_SCANCODE_D] ? 1.0f : 0.0f) - (keys[SDL_SCANCODE_A] ? 1.0f : 0.0f);
                    input.jump = keys[SDL_SCANCODE_SPACE] != 0;
                    input.sprint = keys[SDL_SCANCODE_LCTRL] != 0;
                    input.sneak = keys[SDL_SCANCODE_LSHIFT] != 0;
                }
                player.update(dt, input, camera.yaw, world);
                chunks.update(player.pos);
                camera.pos = player.eyePos();

                // --- Render ------------------------------------------------
                int w = 0, h = 0;
                SDL_GL_GetDrawableSize(window, &w, &h);
                if (w != lastW || h != lastH) {
                    glViewport(0, 0, w, h);
                    lastW = w;
                    lastH = h;
                }
                const float aspect = h > 0 ? static_cast<float>(w) / static_cast<float>(h) : 1.0f;

                glClearColor(palette::red(palette::kNight), palette::green(palette::kNight),
                             palette::blue(palette::kNight), 1.0f);
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

                terrainRenderer.begin(camera.viewProj(aspect), camera.pos);
                chunks.draw(terrainRenderer);

                if (inventoryOpen) {
                    int ww = 0, wh = 0, mx = 0, my = 0;
                    SDL_GetWindowSize(window, &ww, &wh);
                    SDL_GetMouseState(&mx, &my);
                    const float scale = ww > 0 ? static_cast<float>(w) / static_cast<float>(ww) : 1.0f;
                    hud.begin(w, h);
                    drawInventory(hud, inventory, w, h, static_cast<float>(mx) * scale,
                                  static_cast<float>(my) * scale);
                    hud.flush();
                }

                SDL_GL_SwapWindow(window);

                // --- Title bar: FPS + inventory fill ----------------------
                ++frames;
                fpsTimer += dt;
                if (fpsTimer >= 0.5) {
                    char title[192];
                    const float tNorm = world.temperature(player.pos.x, player.pos.z);
                    std::snprintf(title, sizeof(title),
                                  "Umbra Line | %.0f FPS | %s %.0f C | Inventory %d/%d (tier %d) | Chunks %zu",
                                  frames / fpsTimer, WorldGen::zoneName(WorldGen::zoneOf(tNorm)),
                                  world.temperatureCelsius(player.pos.x, player.pos.z),
                                  inventory.usedSlots(), inventory.capacity(), inventory.tier() + 1,
                                  chunks.size());
                    SDL_SetWindowTitle(window, title);
                    fpsTimer = 0.0;
                    frames = 0;
                }
            }
        }
    }  // GL objects are destroyed here, while the context is still alive

    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return exitCode;
}
