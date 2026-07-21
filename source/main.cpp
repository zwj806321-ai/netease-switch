/**
 * @file main.cpp
 * @brief Netease Switch — 应用入口
 *
 * Nintendo Switch 网易云音乐播放器
 * C++17 / SDL2 / libcurl / NeteaseCloudMusicApi
 */

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "App.h"

int main(int argc, char* argv[]) {
    // --- SDL 初始化 ---
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) < 0) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return -1;
    }

    // --- SDL_image ---
    int imgFlags = IMG_INIT_JPG | IMG_INIT_PNG;
    if ((IMG_Init(imgFlags) & imgFlags) != imgFlags) {
        SDL_Log("IMG_Init failed: %s", IMG_GetError());
        SDL_Quit();
        return -1;
    }

    // --- SDL_ttf ---
    if (TTF_Init() < 0) {
        SDL_Log("TTF_Init failed: %s", TTF_GetError());
        IMG_Quit();
        SDL_Quit();
        return -1;
    }

    // --- 窗口 (1280x720 = Switch 手持模式原生分辨率) ---
    SDL_Window* window = SDL_CreateWindow(
        "Netease Switch",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1280, 720,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return -1;
    }

    // --- 渲染器 ---
    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!renderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return -1;
    }

    // --- 初始化应用 ---
    App app;
    if (!app.init(window, renderer)) {
        SDL_Log("App init failed");
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return -1;
    }

    // --- 主循环 ---
    bool running = true;
    SDL_Event event;
    Uint32 lastTick = SDL_GetTicks();

    while (running) {
        // 计算 delta time
        Uint32 currentTick = SDL_GetTicks();
        float deltaTime = (currentTick - lastTick) / 1000.0f;
        lastTick = currentTick;

        // 事件处理
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;

                case SDL_KEYDOWN:
                    // Plus 键退出 (Switch)
                    if (event.key.keysym.sym == SDLK_PLUS) {
                        running = false;
                    }
                    break;

                default:
                    // 其他事件交给 App 处理
                    app.handleEvent(event);
                    break;
            }
        }

        // 更新
        app.update(deltaTime);

        // 渲染
        app.render();
    }

    // --- 清理 ---
    app.cleanup();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}
