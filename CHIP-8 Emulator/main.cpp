#include <SDL.h>
#include <iostream>
#include "chip8.h"

// CHIP-8 native resolution
const int CHIP8_WIDTH = 64;
const int CHIP8_HEIGHT = 32;

// Window scaling factor
const int SCALE = 10;

int main(int argc, char* argv[])
{
    // ---------------- SDL INIT ----------------
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_AUDIO) < 0)
    {
        std::cout << "SDL initialization failed\n";
        return -1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "CHIP-8 Emulator",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        CHIP8_WIDTH * SCALE,
        CHIP8_HEIGHT * SCALE,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    // ---------------- CHIP-8 INIT ----------------
    chip8 emulator;
    emulator.loadGame("pong.ch8"); // Make sure pong.ch8 is in the same folder as the exe

    bool running = true;
    SDL_Event event;

    // ---------------- MAIN LOOP ----------------
    while (running)
    {
        // ---------- EVENTS ----------
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
        }

        // ---------- INPUT ----------
        const Uint8* keystate = SDL_GetKeyboardState(NULL);

        emulator.key[0x1] = keystate[SDL_SCANCODE_1];
        emulator.key[0x2] = keystate[SDL_SCANCODE_2];
        emulator.key[0x3] = keystate[SDL_SCANCODE_3];
        emulator.key[0xC] = keystate[SDL_SCANCODE_4];

        emulator.key[0x4] = keystate[SDL_SCANCODE_Q];
        emulator.key[0x5] = keystate[SDL_SCANCODE_W];
        emulator.key[0x6] = keystate[SDL_SCANCODE_E];
        emulator.key[0xD] = keystate[SDL_SCANCODE_R];

        emulator.key[0x7] = keystate[SDL_SCANCODE_A];
        emulator.key[0x8] = keystate[SDL_SCANCODE_S];
        emulator.key[0x9] = keystate[SDL_SCANCODE_D];
        emulator.key[0xE] = keystate[SDL_SCANCODE_F];

        emulator.key[0xA] = keystate[SDL_SCANCODE_Z];
        emulator.key[0x0] = keystate[SDL_SCANCODE_X];
        emulator.key[0xB] = keystate[SDL_SCANCODE_C];
        emulator.key[0xF] = keystate[SDL_SCANCODE_V];

        // ---------- CPU ----------
        // Run multiple cycles per frame for smooth execution
        for (int i = 0; i < 10; i++)
            emulator.cycle();

        // ---------- DRAW ----------
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        for (int y = 0; y < CHIP8_HEIGHT; y++)
        {
            for (int x = 0; x < CHIP8_WIDTH; x++)
            {
                if (emulator.gfx[x + y * CHIP8_WIDTH])
                {
                    SDL_Rect pixel;
                    pixel.x = x * SCALE;
                    pixel.y = y * SCALE;
                    pixel.w = SCALE;
                    pixel.h = SCALE;
                    SDL_RenderFillRect(renderer, &pixel);
                }
            }
        }

        SDL_RenderPresent(renderer);

        SDL_Delay(16); // ~60 FPS
    }

    // ---------------- CLEANUP ----------------
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
