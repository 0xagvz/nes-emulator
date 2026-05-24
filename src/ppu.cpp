#include "ppu.h"
#include <cstdlib>

ppu::ppu() {}


uint8_t ppu::read(uint16_t addr) {
    // TODO: Implement PPU Register reads
    return 0x00;
}

void ppu::write(uint16_t addr, uint8_t data) {
    // TODO: Implement PPU Register writes
}

uint8_t ppu::ppu_read(uint16_t addr) {
    uint8_t data = 0;
    switch (addr) {
        case 0x0002:
            data = status;
            status &= 0x7F; 
            nmi = false;
            break;   
    }
    return data;
}

void ppu::ppu_write(uint16_t addr, uint8_t data) {
    addr &= 0x3FFF;
    if (cart->ppu_write(addr, data)) {
    }
}

void ppu::draw_pattern_table(uint8_t index) {
    uint16_t table_offset = (index == 1) ? 0x1000 : 0x0000;
    uint32_t colors[4] = { 0xFF000000, 0xFF555555, 0xFFAAAAAA, 0xFFFFFFFF };

    for (int tile = 0; tile < 256; tile++) {
        uint16_t tile_x = tile % 16;
        uint16_t tile_y = tile / 16;
        
        for (int row = 0; row < 8; row++) {
            uint8_t lsb = ppu_read(table_offset + tile * 16 + row);
            uint8_t msb = ppu_read(table_offset + tile * 16 + row + 8);
            
            for (int col = 0; col < 8; col++) {
                uint8_t pixel = ((lsb & 0x01) << 1) | (msb & 0x01);
                lsb >>= 1;
                msb >>= 1;

                int screen_x = (tile_x * 8) + (7 - col) + (index * 128); // index0 a la izq, index1 a la dcha
                int screen_y = tile_y * 8 + row;
                
                screen[screen_y * 256 + screen_x] = colors[pixel];
            }
        }
    }
}

void ppu::clock(){
    cycle++;
    if (cycle >= 341) {
        cycle = 0;
        scanline++;
        if (scanline >= 261) {
            scanline = -1;
            frame_complete = true;
        }
        if (scanline == 241 && cycle == 1) {
            status |= (1 << 7);
            nmi = true;
        }
        if (scanline == -1 && cycle == 1){
            status &= ~(1<<7);
        }
    }
}