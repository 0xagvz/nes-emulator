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


        struct RenderSprite {
            uint8_t y;
            uint8_t x;
            uint8_t index;
            uint8_t attribute;
            uint8_t pallete;
            bool flipX;
            bool flipY;
        };

        std::array<RenderSprite, 8> scanline_sprites{};

        int scanline_sprite_count = 0;
        std::array<uint8_t, 256> OAM;

        uint8_t oam_addr;
        struct OAMData {
            uint8_t y; // pos y
            uint8_t index; // Layer of the sprite (0-63) in the screen
            uint8_t attribute; // bit 0-1 palette, bit 5 priority, bit 6-7 flip
            uint8_t x; // pos x
            bool flipY; // bit 7 of attribute, flip vertical
            bool flipX; // bit 6 of attribute, flip horizontal
            uint8_t pallete; // bit 0-1 of attribute, palette index
        };

        OAMData get_sprite(uint8_t index);
        void set_sprite(uint8_t index, const OAMData& data);
        
        void clock();

        void draw_pattern_table(uint8_t index);

        uint8_t status = 0x00;
        bool nmi = false;

    private:
        uint8_t control = 0x00;
    public:
        uint8_t get_control() { return control; }
        uint8_t ppu_read_public(uint16_t addr) { return ppu_read(addr); }
    private:
        void build_visible_sprites(int y);
        uint8_t mask = 0x00;
        uint8_t ppu_data_buffer = 0x00;
        uint16_t vram_addr = 0x0000;
        uint16_t tram_addr = 0x0000;
        uint16_t render_vram_addr = 0x0000;
        uint8_t fine_x = 0x00;
        bool address_latch = false;

        std::array<uint8_t, 2048> vram;
        std::array<uint8_t, 32> palette;

        int16_t scanline = 0;  
        int16_t cycle    = 0;  

};
