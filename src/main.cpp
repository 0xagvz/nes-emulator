#include <SDL2/SDL.h>
#include "bus.h"
#include <iostream>
#include <memory>
#include <chrono>
#include <thread>

const auto frame_duration = std::chrono::microseconds(16639);

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "Usage: " << argv[0] << " <rom_file.nes>\n";
        return -1;
    }

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
        return -1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "NES Emulator",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        256,
        240,
        SDL_WINDOW_SHOWN);

    if (!window)
    {
        SDL_Log("Failed to create window: %s", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED);

    if (!renderer)
    {
        SDL_Log("Failed to create renderer: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    SDL_Texture *texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        256,
        240);

    bus nes_bus;
    std::unique_ptr<cartridge> cart;

    try
    {
        cart = std::make_unique<cartridge>(argv[1]);
        nes_bus.cart = cart.get();
        nes_bus.ppu_instance.cart = cart.get();
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error loading cart: "
                  << e.what() << "\n";
        return -1;
    }

    nes_bus.cpu_instance.reset();

    bool quit = false;
    SDL_Event event;

    auto release_all_buttons = [&]()
    {
        for (int button = joypad::A;
             button <= joypad::Right;
             ++button)
        {

            nes_bus.controller1.set_button_state(
                static_cast<uint8_t>(button),
                false);

            nes_bus.controller2.set_button_state(
                static_cast<uint8_t>(button),
                false);
        }
    };

    auto poll_keyboard_state = [&]()
    {
        SDL_PumpEvents();

        const Uint8 *keys =
            SDL_GetKeyboardState(nullptr);

        nes_bus.controller1.set_button_state(
            joypad::A,
            keys[SDL_SCANCODE_Z]);

        nes_bus.controller1.set_button_state(
            joypad::B,
            keys[SDL_SCANCODE_X]);

        nes_bus.controller1.set_button_state(
            joypad::Start,
            keys[SDL_SCANCODE_RETURN] ||
                keys[SDL_SCANCODE_KP_ENTER]);

        nes_bus.controller1.set_button_state(
            joypad::Select,
            keys[SDL_SCANCODE_RSHIFT] ||
                keys[SDL_SCANCODE_LSHIFT]);

        nes_bus.controller1.set_button_state(
            joypad::Up,
            keys[SDL_SCANCODE_UP]);

        nes_bus.controller1.set_button_state(
            joypad::Down,
            keys[SDL_SCANCODE_DOWN]);

        nes_bus.controller1.set_button_state(
            joypad::Left,
            keys[SDL_SCANCODE_LEFT]);

        nes_bus.controller1.set_button_state(
            joypad::Right,
            keys[SDL_SCANCODE_RIGHT]);
    };

    int frame_count = 0;

    auto last_time =
        std::chrono::high_resolution_clock::now();

    while (!quit)
    {
        auto frame_start =
            std::chrono::high_resolution_clock::now();

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                quit = true;
            }
            else if (
                event.type == SDL_WINDOWEVENT &&
                event.window.event ==
                    SDL_WINDOWEVENT_FOCUS_LOST)
            {
                release_all_buttons();
            }
        }

        poll_keyboard_state();

        nes_bus.ppu_instance.frame_complete =
            false;

        while (
            !nes_bus.ppu_instance.frame_complete &&
            !quit)
        {
            nes_bus.cpu_instance
                .execute_instruction();

            for (
                int i = 0;
                i < 3 *
                        nes_bus.cpu_instance
                            .last_cycles;
                i++)
            {
                nes_bus.ppu_instance.clock();

                if (
                    nes_bus.ppu_instance.nmi)
                {
                    nes_bus.ppu_instance.nmi =
                        false;

                    nes_bus.cpu_instance
                        .nmi();
                }
            }
        }

        SDL_UpdateTexture(
            texture,
            NULL,
            nes_bus.ppu_instance
                .screen.data(),
            256 * sizeof(uint32_t));

        frame_count++;

        auto current_time =
            std::chrono::
                high_resolution_clock::now();

        auto elapsed =
            std::chrono::duration_cast<
                std::chrono::milliseconds>(
                current_time - last_time)
                .count();

        if (elapsed >= 1000)
        {
            double fps =
                (frame_count * 1000.0) /
                elapsed;

            std::cout
                << "FPS: "
                << fps
                << std::endl;

            frame_count = 0;
            last_time = current_time;
        }

        SDL_RenderClear(renderer);
        SDL_RenderCopy(
            renderer,
            texture,
            NULL,
            NULL);
        SDL_RenderPresent(renderer);

        auto frame_end =
            std::chrono::high_resolution_clock::now();

        auto frame_elapsed =
            frame_end - frame_start;

        if (
            frame_elapsed <
            frame_duration)
        {
            std::this_thread::sleep_for(
                frame_duration -
                frame_elapsed);
        }
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}