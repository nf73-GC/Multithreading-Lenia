#include <iostream>
#include <SDL3/SDL.h>
#include <vector>

#include "GameManager.h"
#include "defines.h"
#include "PerlinNoise.h"
#include "TaskScheduler.h"

int Init(SDL_Window*& window, SDL_Renderer*& renderer, SDL_Texture*& texture)
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    window = SDL_CreateWindow(
        "Lenia",
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        0
    );

    if (window == NULL) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    renderer = SDL_CreateRenderer(
        window,
        NULL
    );

    if (renderer == NULL) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());

        SDL_DestroyWindow(window);
        SDL_Quit();

        return EXIT_FAILURE;
    }

    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA128_FLOAT,
        SDL_TEXTUREACCESS_STREAMING,
        GRID_WIDTH,
        GRID_HEIGHT
    );

    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    if (texture == NULL) {
        fprintf(stderr, "SDL_CreateTexture failed: %s\n", SDL_GetError());

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();

        return EXIT_FAILURE;
    }

    return 0;
}

int main()
{
    srand(time(0));

    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;
    SDL_Event event;

    if (Init(window, renderer, texture) != 0)
        return -1;

    const float target_frame = 1.f / (float)TARGET_FPS;

    bool isRunning = true;

    while (isRunning) {
        uint64_t start = SDL_GetPerformanceCounter();

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                isRunning = false;
            }

            GameManager::Get()->HandleEvent(event);
        }

        uint64_t end = SDL_GetPerformanceCounter();
        float elapsed = (float)(end - start) / (float)SDL_GetPerformanceFrequency();

        if (elapsed < target_frame) {
            SDL_Delay((uint32_t)((target_frame - elapsed) * 1000.f));  
            GameManager::Get()->Update(target_frame - elapsed);
        }
        else
            GameManager::Get()->Update(elapsed);
    
        SDL_UpdateTexture(
            texture, 
            NULL,
            GameManager::Get()->grid.GetPixels().data(),
            (int)(GRID_WIDTH * sizeof(Pixel))
        );

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, NULL, &GameManager::Get()->plane);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;

}
