#include <iostream>
#include <SDL3/SDL.h>
#include <vector>

#include "GameManager.h"
#include "defines.h"

int main()
{
    srand(time(0));

    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;
    SDL_Event event;

    const double target_frame = 1.0 / 144.0;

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

    bool isRunning = true;
    uint32_t frame = 1;

    std::vector<Pixel> pixels = {};
    pixels.resize(GRID_WIDTH * GRID_HEIGHT, Pixel{ 1, 1, 1, 1});

    SDL_FRect rect = {(WINDOW_WIDTH - GRID_WIDTH) * 0.5f, (WINDOW_HEIGHT - GRID_HEIGHT) * 0.5f, GRID_WIDTH, GRID_HEIGHT};

    /* Frame loop */
    while (isRunning) {
        uint64_t start = SDL_GetPerformanceCounter();

        /* Poll events */
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                isRunning = false;
            }
            //engine.handleEvent(event);
        }

        //engine.mainLoop();

        /* Copy contents of the framebuffer to our SDL texture */
        SDL_UpdateTexture(
            texture,
            NULL,
            pixels.data(),
            (int)(GRID_WIDTH * sizeof(Pixel))
        );

        /* Render texture and display the renderer */
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);

        SDL_RenderTexture(renderer, texture, NULL, &rect);

        SDL_RenderPresent(renderer);

        uint64_t end = SDL_GetPerformanceCounter();
        double elapsed = (double)(end - start) / (double)SDL_GetPerformanceFrequency();
        /* Cap the framerate to 60 FPS (16 milliseconds each frame) */
        if (elapsed < target_frame) {
            SDL_Delay((uint32_t)((target_frame - elapsed) * 1000.0));
        }

        frame++;
    }

    /* Free all the SDL resources we created */
    //SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;

}
