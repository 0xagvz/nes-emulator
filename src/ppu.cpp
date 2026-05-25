#include "ppu.h"
#include <cstdlib>

ppu::ppu() {
    screen.fill(0xFF000000);
    vram.fill(0x00);
    palette.fill(0x00);
    OAM.fill(0x00);
    oam_addr = 0x00;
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
        case 0x0004: {// OAMDATA 
            return OAM[oam_addr];
        }
        case 0x0007: {
            uint8_t data = ppu_read(vram_addr);
            vram_addr += ((control & 0x04) ? 32 : 1);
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
        case 0x0003: // OAMADDR
            oam_addr = data;
            break;
        case 0x0004: // OAMDATA
            OAM[oam_addr++] = data;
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
                if (cart != nullptr && cart->vertical_mirroring) {
                    table = table % 2;
                } else {
                    table = table / 2;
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
        if (cart != nullptr && cart->vertical_mirroring) {
            table = table % 2;
        } else {
            table = table / 2;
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

                int screen_x = (tile_x * 8) + (7 - col) + (index * 128); 
                int screen_y = tile_y * 8 + row;
                
                screen[screen_y * 256 + screen_x] = colors[pixel];
            }
        }
    }
}


ppu::OAMData ppu::get_sprite(uint8_t index) {
    OAMData data;
    data.y         = OAM[index * 4];
    data.index     = OAM[index * 4 + 1];
    data.attribute = OAM[index * 4 + 2];
    data.x         = OAM[index * 4 + 3];
    data.flipX     = (data.attribute & 0x40) != 0;
    data.flipY     = (data.attribute & 0x80) != 0;
    data.pallete   = data.attribute & 0x03;
    return data;
}

void ppu::set_sprite(uint8_t index, const OAMData& data) {
    uint8_t attr = (data.attribute & 0x38)          // bits 3-5 sin tocar (prioridad, etc)
                 | (data.pallete & 0x03)             // bits 0-1: paleta
                 | (data.flipX ? 0x40 : 0x00)        // bit 6: flip horizontal
                 | (data.flipY ? 0x80 : 0x00);       // bit 7: flip vertical
    OAM[index * 4]     = data.y;
    OAM[index * 4 + 1] = data.index;
    OAM[index * 4 + 2] = attr;
    OAM[index * 4 + 3] = data.x;
}
void ppu::build_visible_sprites(int y) {
    scanline_sprite_count = 0;
    const int sprite_height = (control & 0x20) ? 16 : 8;

    for (int i = 0; i < 64; ++i) {
        auto s = get_sprite(i);

        const int sprite_y = s.y + 1;
        if (y < sprite_y || y >= sprite_y + sprite_height) {
            continue;
        }

        if (scanline_sprite_count < 8) {
            scanline_sprites[scanline_sprite_count++] = {
                s.y, s.x, s.index, s.attribute, s.pallete, s.flipX, s.flipY
            };
        } else {
            status |= 0x20;
            break;
        }
    }
}

void ppu::clock() {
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

    const bool show_bg = (mask & 0x08) != 0;
    const bool show_sprites = (mask & 0x10) != 0;
    const bool show_bg_left = (mask & 0x02) != 0;
    const bool show_sprites_left = (mask & 0x04) != 0;

    if (scanline >= 0 && scanline < 240) {
        if (cycle == 0) {
            render_vram_addr = tram_addr;
            build_visible_sprites(scanline);
        }

        if (cycle >= 1 && cycle <= 256) {
            const int x = cycle - 1;
            const int y = scanline;

            uint8_t bg_pixel = 0;
            uint8_t bg_palette = 0;
            bool bg_opaque = false;

            if (show_bg && (x >= 8 || show_bg_left)) {
                const uint16_t base_nt_x = (render_vram_addr >> 10) & 0x01;
                const uint16_t base_nt_y = (render_vram_addr >> 11) & 0x01;
                const uint16_t base_coarse_x = render_vram_addr & 0x001F;
                const uint16_t base_coarse_y = (render_vram_addr >> 5) & 0x001F;
                const uint16_t base_fine_y = (render_vram_addr >> 12) & 0x07;

                const int bg_x0 = (base_nt_x * 256) + (base_coarse_x * 8) + fine_x;
                const int bg_y = (base_nt_y * 240) + (base_coarse_y * 8) + base_fine_y + y;

                const int world_x = bg_x0 + x;
                const uint16_t tile_x = (world_x >> 3) & 31;
                const uint16_t tile_y = (bg_y >> 3) % 30;
                const uint16_t nt_x = (world_x >> 8) & 1;
                const uint16_t nt_y = (bg_y / 240) & 1;

                const uint16_t nt_addr = 0x2000 + ((nt_y * 2) + nt_x) * 0x0400;
                const uint8_t tile = ppu_read(nt_addr + (tile_y * 32) + tile_x);

                const uint16_t at_addr = nt_addr + 0x03C0 + (tile_y / 4) * 8 + (tile_x / 4);
                const uint8_t attribute = ppu_read(at_addr);
                const uint8_t quadrant = ((tile_y & 0x02) ? 4 : 0) | ((tile_x & 0x02) ? 2 : 0);
                bg_palette = (attribute >> quadrant) & 0x03;

                const uint16_t bg_table = (control & 0x10) ? 0x1000 : 0x0000;
                const uint8_t fine_y_bg = bg_y & 0x07;
                const uint8_t fine_x_bg = world_x & 0x07;

                const uint16_t pattern_addr = bg_table + tile * 16 + fine_y_bg;
                const uint8_t lsb = ppu_read(pattern_addr);
                const uint8_t msb = ppu_read(pattern_addr + 8);
                const uint8_t bit = 7 - fine_x_bg;

                bg_pixel = ((lsb >> bit) & 0x01) | (((msb >> bit) & 0x01) << 1);
                bg_opaque = (bg_pixel != 0);
            }

            uint8_t bg_entry = 0x00;
            if (bg_opaque) {
                bg_entry = ppu_read(0x3F00 + (bg_palette << 2) + bg_pixel) & 0x3F;
            } else {
                bg_entry = ppu_read(0x3F00) & 0x3F;
            }

            uint32_t final_color = nes_palette[bg_entry];
            bool sprite0_hit = false;

            if (show_sprites && (x >= 8 || show_sprites_left)) {
                for (int s = 0; s < scanline_sprite_count; ++s) {
                    const auto& sprite = scanline_sprites[s];
                    const int sprite_height = (control & 0x20) ? 16 : 8;

                    const int spriteX = sprite.x;
                    const int spriteY = sprite.y + 1;

                    if (x < spriteX || x >= spriteX + 8) continue;
                    if (y < spriteY || y >= spriteY + sprite_height) continue;

                    int col = x - spriteX;
                    int row = y - spriteY;

                    if (sprite.flipY) row = sprite_height - 1 - row;
                    if (sprite.flipX) col = 7 - col;

                    uint16_t sprite_table = (control & 0x08) ? 0x1000 : 0x0000;
                    uint16_t sprite_index = sprite.index;

                    if (control & 0x20) {
                        sprite_table = (sprite.index & 0x01) ? 0x1000 : 0x0000;
                        sprite_index &= 0xFE;
                        if (row >= 8) {
                            sprite_index++;
                            row -= 8;
                        }
                    }

                    const uint16_t pattern_addr = sprite_table + sprite_index * 16 + row;

                    const uint8_t lsb = ppu_read(pattern_addr);
                    const uint8_t msb = ppu_read(pattern_addr + 8);
                    const uint8_t bit = 7 - col;

                    const uint8_t sp_pixel = ((lsb >> bit) & 0x01) | (((msb >> bit) & 0x01) << 1);
                    if (sp_pixel == 0) continue;

                    if (s == 0 && bg_opaque) {
                        sprite0_hit = true;
                    }

                    const bool behind_bg = (sprite.attribute & 0x20) != 0;
                    if (behind_bg && bg_opaque) {
                        continue;
                    }

                    const int palette_base = 0x3F10 + ((sprite.pallete & 0x03) << 2);
                    const uint8_t sp_entry = ppu_read(palette_base + sp_pixel) & 0x3F;
                    final_color = nes_palette[sp_entry];
                    break;
                }
            }

            screen[y * 256 + x] = final_color;

            if (sprite0_hit) {
                status |= 0x40;
            }
        }
    }

    if (scanline == 241 && cycle == 1) {
        status |= 0x80;
        frame_complete = true;
        if (control & 0x80) {
            nmi = true;
        }
    }

    if (scanline == -1 && cycle == 1) {
        status &= ~0x80;
        status &= ~0x40;
        status &= ~0x20;
        frame_complete = false;
    }

    cycle++;
    if (cycle >= 341) {
        cycle = 0;
        scanline++;
        if (scanline >= 261) {
            scanline = -1;
        }
    }
}
