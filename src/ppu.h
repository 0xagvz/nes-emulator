#pragma once
#include <cstdint>
#include <array>
#include "cartridge.h"

class ppu{
    public:
        ppu();

        uint8_t read(uint16_t addr);
        void write(uint16_t addr, uint8_t data);

        uint8_t ppu_read(uint16_t addr);
        void ppu_write(uint16_t addr, uint8_t data);
        
        cartridge* cart = nullptr;

        std::array<uint32_t, 256 * 240> screen;
        bool frame_complete = false;

        void clock();
        void draw_pattern_table(uint8_t index);

        uint8_t status = 0x00;
        bool nmi = false;

    private:
        std::array<uint8_t, 2048> vram;
        std::array<uint8_t, 32> palette;

        int16_t scanline = 0;  
        int16_t cycle    = 0;  
};