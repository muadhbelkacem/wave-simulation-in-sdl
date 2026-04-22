#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600
#define DAMPING 0.99f

float *buffer1;
float *buffer2;
int cols = WIDTH;
int rows = HEIGHT;

void swap_buffers() {
    float *tmp = buffer1;
    buffer1 = buffer2;
    buffer2 = tmp;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Wave Simulation", WIDTH, HEIGHT, 0);
    if (!window) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture *texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
    if (!texture) {
        SDL_Log("SDL_CreateTexture failed: %s", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    buffer1 = (float *)calloc(WIDTH * HEIGHT, sizeof(float));
    buffer2 = (float *)calloc(WIDTH * HEIGHT, sizeof(float));
    uint32_t *pixels = (uint32_t *)malloc(WIDTH * HEIGHT * sizeof(uint32_t));

    bool quit = false;
    SDL_Event event;

    while (!quit) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                quit = true;
            } else if (event.type == SDL_EVENT_MOUSE_MOTION || event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                if (event.motion.state & SDL_BUTTON_LMASK) {
                    int x = (int)event.motion.x;
                    int y = (int)event.motion.y;
                    if (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1) {
                        buffer1[y * WIDTH + x] = 255.0f;
                    }
                }
            }
        }

        // Wave simulation step
        for (int y = 1; y < HEIGHT - 1; y++) {
            for (int x = 1; x < WIDTH - 1; x++) {
                buffer2[y * WIDTH + x] = (
                    buffer1[y * WIDTH + (x - 1)] +
                    buffer1[y * WIDTH + (x + 1)] +
                    buffer1[(y - 1) * WIDTH + x] +
                    buffer1[(y + 1) * WIDTH + x]
                ) / 2.0f - buffer2[y * WIDTH + x];
                buffer2[y * WIDTH + x] *= DAMPING;
            }
        }

        // Prepare pixels for rendering
        for (int i = 0; i < WIDTH * HEIGHT; i++) {
            float val = buffer2[i];
            if (val > 255.0f) val = 255.0f;
            if (val < 0.0f) val = 0.0f;
            uint8_t c = (uint8_t)val;
            pixels[i] = (0xFF << 24) | (c << 16) | (c << 8) | c;
        }

        SDL_UpdateTexture(texture, NULL, pixels, WIDTH * sizeof(uint32_t));
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);

        swap_buffers();
    }

    free(buffer1);
    free(buffer2);
    free(pixels);
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
