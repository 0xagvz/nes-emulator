#include <SDL2/SDL.h>
#include "bus.h"
#include <iostream>
#include <memory>
#include <chrono>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <rom_file.nes>\n";
        return -1;
    }

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
        return -1;
    }

    SDL_Window* window = SDL_CreateWindow("NES Emulator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 256, 240, SDL_WINDOW_SHOWN);
    
    if (!window) {
        SDL_Log("Failed to create window: %s", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        SDL_Log("Failed to create renderer: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 256, 240);

    bus nes_bus;
    std::unique_ptr<cartridge> cart;
    try {
        cart = std::make_unique<cartridge>(argv[1]);
        nes_bus.cart = cart.get();
        nes_bus.ppu_instance.cart = cart.get();
    } catch (const std::exception& e) {
        std::cerr << "Error loading cart: " << e.what() << "\n";
        return -1;
    }

    nes_bus.cpu_instance.reset();

    bool quit = false;
    SDL_Event event;

    // FPS counter
    int frame_count = 0;
    auto last_time = std::chrono::high_resolution_clock::now();

    while (!quit) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                quit = true;
            }
        }

        nes_bus.ppu_instance.frame_complete = false;

        while (!nes_bus.ppu_instance.frame_complete && !quit) {
            nes_bus.cpu_instance.execute_instruction();

            for (int i = 0; i < 3 * nes_bus.cpu_instance.last_cycles; i++) {
                nes_bus.ppu_instance.clock();

                if (nes_bus.ppu_instance.nmi) {
                    nes_bus.ppu_instance.nmi = false;
                    nes_bus.cpu_instance.nmi();
                }
            }
        }


        SDL_UpdateTexture(texture, NULL, nes_bus.ppu_instance.screen.data(), 256 * sizeof(uint32_t));

        // FPS counter
        frame_count++;
        auto current_time = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(current_time - last_time).count();
        
        if (elapsed >= 1000) {
            double fps = (frame_count * 1000.0) / elapsed;
            std::cout << "FPS: " << fps << std::endl;
            frame_count = 0;
            last_time = current_time;
        }

        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
