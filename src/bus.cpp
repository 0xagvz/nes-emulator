#include "bus.h"
#include <cstdio>
#include "ram.h"
#include "cartridge.h"

ram ram_instance;

uint8_t bus::write(uint16_t ram_address, uint8_t data) {
    if (ram_address < 0x2000) {
        // RAM
        ram_instance.write(ram_address, data);
    } else if (ram_address < 0x4000) {
        // PPU (Mirrored every 8 bytes)
        ppu_instance.write(ram_address & 0x0007, data);
    } else if (ram_address ==  0x4014) {
        uint16_t base_addr = (uint16_t)data << 8;
        for (int i = 0; i < 256; i++) {
            ppu_instance.OAM[i] = read(base_addr + i);
        }
        return 0;
    } else if (ram_address == 0x4016) {
        // Joypad
        controller1.write(data);
        controller2.write(data);
    } else if (ram_address == 0x4017) {
    } else if (ram_address < 0x4018) {
        // APU and I/O
    } else if (ram_address < 0x4020) {
        // None
    } else if (ram_address <= 0xFFFF) {
        // Cartridge
        if (cart != nullptr) {
            cart->write(ram_address, data);
        }
    }
    return 0;
}

uint8_t bus::read(uint16_t ram_address) {
    if (ram_address < 0x2000) {
        // RAM
        return ram_instance.read(ram_address);
    } else if (ram_address < 0x4000) {
        // PPU (Mirrored every 8 bytes)
        return ppu_instance.read(ram_address & 0x0007);
    } else if (ram_address == 0x4016) {
        // Joypad
        return controller1.read();
    } else if (ram_address == 0x4017) {
        // Joypad 2
        return controller2.read();
    } else if (ram_address < 0x4018) {
        // APU and I/O
    } else if (ram_address < 0x4020) {
        // None
    } else if (ram_address <= 0xFFFF) {
        // Cartridge
        uint8_t data = 0;
        if (cart != nullptr) {
            cart->read(ram_address, data);
        }
        return data;
    }
    return 0;
}
