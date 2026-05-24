#include <SDL2/SDL.h>
#include "bus.h"
#include <iostream>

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
    
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if (!window) {
        SDL_Log("Failed to create window: %s", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 256, 240);

    bus nes_bus;
    cartridge* cart;
    try {
        cart = new cartridge(argv[1]);
        nes_bus.cart = cart;
        nes_bus.ppu_instance.cart = cart;
    } catch (const std::exception& e) {
        std::cerr << "Error loading cart: " << e.what() << "\n";
        return -1;
    }

    nes_bus.cpu_instance.reset();

    bool quit = false;
    SDL_Event event;

    while (!quit) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                quit = true;
            }
        }

        nes_bus.cpu_instance.execute_instruction();

        for(int i=0; i<3 * 10; i++) {
            nes_bus.ppu_instance.clock();
            
            if(nes_bus.ppu_instance.nmi) {
                nes_bus.ppu_instance.nmi = false;
                nes_bus.cpu_instance.nmi();
            }
        }
        
        nes_bus.ppu_instance.frame_complete = false;

        nes_bus.ppu_instance.draw_pattern_table(0);
        nes_bus.ppu_instance.draw_pattern_table(1);

        SDL_UpdateTexture(texture, NULL, nes_bus.ppu_instance.screen.data(), 256 * sizeof(uint32_t));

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
