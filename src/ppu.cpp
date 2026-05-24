#include "ppu.h"
#include <cstdlib>

ppu::ppu() {
    screen.fill(0xFF000000);
    vram.fill(0x00);
    palette.fill(0x00);
}


uint8_t ppu::read(uint16_t addr) {
    addr &= 0x0007;
    switch (addr) {
        case 0x0002: {
            uint8_t data = status;
            status &= 0x7F;
            address_latch = false;
            nmi = false;
            return data;
        }
        case 0x0007: {
            uint8_t data = ppu_read(vram_addr);
            if (vram_addr >= 0x3F00) {
                ppu_data_buffer = data;
                return data;
            }
            uint8_t result = ppu_data_buffer;
            ppu_data_buffer = data;
            return result;
        }
        default:
            return 0x00;
    }
}

void ppu::write(uint16_t addr, uint8_t data) {
    addr &= 0x0007;
    switch (addr) {
        case 0x0000:
            control = data;
            tram_addr = (tram_addr & 0xF3FF) | ((data & 0x03) << 10);
            break;
        case 0x0001:
            mask = data;
            break;
        case 0x0005:
            if (!address_latch) {
                fine_x = data & 0x07;
                tram_addr = (tram_addr & 0xFFE0) | (data >> 3);
                address_latch = true;
            } else {
                tram_addr = (tram_addr & 0x8FFF) | ((data & 0x07) << 12);
                tram_addr = (tram_addr & 0xFC1F) | ((data & 0xF8) << 2);
                address_latch = false;
            }
            break;
        case 0x0006:
            if (!address_latch) {
                tram_addr = ((uint16_t)(data & 0x3F) << 8) | (tram_addr & 0x00FF);
                address_latch = true;
            } else {
                tram_addr = (tram_addr & 0xFF00) | data;
                vram_addr = tram_addr;
                address_latch = false;
            }
            break;
        case 0x0007:
            ppu_write(vram_addr, data);
            vram_addr += ((control & 0x04) ? 32 : 1);
            break;
        default:
            break;
    }
}

uint8_t ppu::ppu_read(uint16_t addr) {
    uint8_t data = 0;
    addr &= 0x3FFF;

    switch (addr) {
        case 0x0002:
            data = status;
            status &= 0x7F; 
            nmi = false;
            break;   
        default:
            if (addr <= 0x1FFF) {
                if (cart != nullptr) {
                    cart->ppu_read(addr, data);
                }
            } else if (addr >= 0x2000 && addr <= 0x3EFF) {
                uint16_t offset = addr & 0x0FFF;
                uint16_t table = offset / 0x0400;
                uint16_t index = offset & 0x03FF;
                if (cart != nullptr && !cart->vertical_mirroring) {
                    table = table / 2;
                } else {
                    table = table % 2;
                }
                data = vram[(table * 0x0400) + index];
            } else if (addr >= 0x3F00 && addr <= 0x3FFF) {
                uint16_t mirrored = addr & 0x001F;
                if (mirrored == 0x10) mirrored = 0x00;
                if (mirrored == 0x14) mirrored = 0x04;
                if (mirrored == 0x18) mirrored = 0x08;
                if (mirrored == 0x1C) mirrored = 0x0C;
                data = palette[mirrored];
            }
            break;
    }
    return data;
}

void ppu::ppu_write(uint16_t addr, uint8_t data) {
    addr &= 0x3FFF;
    if (addr <= 0x1FFF) {
        if (cart != nullptr) {
            cart->ppu_write(addr, data);
        }
    } else if (addr >= 0x2000 && addr <= 0x3EFF) {
        uint16_t offset = addr & 0x0FFF;
        uint16_t table = offset / 0x0400;
        uint16_t index = offset & 0x03FF;
        if (cart != nullptr && !cart->vertical_mirroring) {
            table = table / 2;
        } else {
            table = table % 2;
        }
        vram[(table * 0x0400) + index] = data;
    } else if (addr >= 0x3F00 && addr <= 0x3FFF) {
        uint16_t mirrored = addr & 0x001F;
        if (mirrored == 0x10) mirrored = 0x00;
        if (mirrored == 0x14) mirrored = 0x04;
        if (mirrored == 0x18) mirrored = 0x08;
        if (mirrored == 0x1C) mirrored = 0x0C;
        palette[mirrored] = data;
    }
}

void ppu::render_screen() {
    static const uint32_t nes_palette[64] = {
        0xFF545454, 0xFF001E74, 0xFF081090, 0xFF300088, 0xFF440064, 0xFF5C0030, 0xFF540400, 0xFF3C1800,
        0xFF202A00, 0xFF083A00, 0xFF004000, 0xFF003C00, 0xFF00323C, 0xFF000000, 0xFF000000, 0xFF000000,
        0xFF989698, 0xFF084CC4, 0xFF3032EC, 0xFF5C1EE4, 0xFF8814B0, 0xFFA01464, 0xFF982220, 0xFF783C00,
        0xFF545A00, 0xFF287200, 0xFF087C00, 0xFF007628, 0xFF006678, 0xFF000000, 0xFF000000, 0xFF000000,
        0xFFECEEEC, 0xFF4C9AEC, 0xFF787CEC, 0xFFB062EC, 0xFFE454EC, 0xFFE45C90, 0xFFE06A64, 0xFFCC7E00,
        0xFFA0AA00, 0xFF74C400, 0xFF4CD020, 0xFF38CC6C, 0xFF38B4CC, 0xFF3C3C3C, 0xFF000000, 0xFF000000,
        0xFFECEEEC, 0xFFA8CCEC, 0xFFBCBCEC, 0xFFD4B2F4, 0xFFECAAE4, 0xFFECAED0, 0xFFE4B4B0, 0xFFE4C490,
        0xFFCCD278, 0xFFB4DE78, 0xFFA8E290, 0xFF98E2B4, 0xFFA0D6E4, 0xFFA0A2A0, 0xFF000000, 0xFF000000
    };

    uint16_t background_table = (control & 0x10) ? 0x1000 : 0x0000;

    for (int y = 0; y < 240; y++) {
        for (int x = 0; x < 256; x++) {
            uint16_t tile_x = x / 8;
            uint16_t tile_y = y / 8;
            uint16_t nt_addr = 0x2000 + tile_y * 32 + tile_x;
            uint8_t tile = ppu_read(nt_addr);
            uint8_t attribute = ppu_read(0x23C0 + (tile_y / 4) * 8 + (tile_x / 4));
            uint8_t quadrant = ((tile_y & 0x02) << 1) | (tile_x & 0x02);
            uint8_t palette_index = (attribute >> quadrant) & 0x03;

            uint16_t fine_y = y % 8;
            uint16_t pattern_addr = background_table + tile * 16 + fine_y;
            uint8_t lsb = ppu_read(pattern_addr);
            uint8_t msb = ppu_read(pattern_addr + 8);
            uint8_t bit = 7 - (x % 8);
            uint8_t pixel = ((lsb >> bit) & 0x01) | (((msb >> bit) & 0x01) << 1);
            uint16_t palette_addr = 0x3F00 + (palette_index * 4) + pixel;
            uint8_t palette_entry = ppu_read(palette_addr) & 0x3F;
            screen[y * 256 + x] = nes_palette[palette_entry];
        }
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
        if (scanline == 241) {
            status |= (1 << 7);
            if (control & 0x80) {
                nmi = true;
            }
        }
        if (scanline == -1){
            status &= ~(1<<7);
        }
    }
}
