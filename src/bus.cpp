#include "bus.h"
#include <cstdio>
#include "ram.h"

ram ram_instance;

uint8_t bus::write(uint16_t ram_address, uint8_t data) {
    if (ram_address < 0x2000) {
        // RAM
        ram_instance.write(ram_address, data);
    } else if (ram_address < 0x4000) {
        // PPU
    } else if (ram_address < 0x4018) {
        // APU and I/O
    } else if (ram_address < 0x4020) {
        // deshabilitado
    } else if (ram_address <= 0xFFFF) {
        // Cartucho
    }
    return 0;
}

uint8_t bus::read(uint16_t ram_address) {
    if (ram_address < 0x2000) {
        // RAM
        return ram_instance.read(ram_address);
    } else if (ram_address < 0x4000) {
        // PPU
    } else if (ram_address < 0x4018) {
        // APU and I/O
    } else if (ram_address < 0x4020) {
        // deshabilitado
    } else if (ram_address <= 0xFFFF) {
        // Cartucho
    }
    return 0;
}