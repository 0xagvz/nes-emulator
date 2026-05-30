#include "cartridge.h"
#include <iostream>
#include <fstream>
#include <cstdint>

cartridge::cartridge(const std::string &file) {    
    std::ifstream ifs(file, std::ios::binary);
    if (!ifs.is_open()) {
        throw std::runtime_error("Failed to open game: " + file);
    }

    uint8_t header[16];
    ifs.read(reinterpret_cast<char*>(header), 16);
    chr_banks = header[5];
    prg_banks = header[4];

    nmapper = (header[7] & 0xF0) | (header[6] >> 4);
    vertical_mirroring = (header[6] & 0x01) != 0;

    prg.resize(prg_banks * 16384);
    ifs.read(reinterpret_cast<char*>(prg.data()), prg.size());

    if (chr_banks == 0) {
        chr.resize(8192);
    } else {
        chr.resize(chr_banks * 8192);
        ifs.read(reinterpret_cast<char*>(chr.data()), chr.size());
    }

    sram.resize(8192, 0);

};

cartridge::~cartridge() = default;

bool cartridge::read(uint16_t addr, uint8_t &data) {
    if (addr >= 0x6000 && addr < 0x8000) {
        data = sram[addr & 0x1FFF];
        return true;
    }
    if (addr >= 0x8000) {
        data = prg[addr % prg.size()];
        return true;
    }
    return false;
}

bool cartridge::write(uint16_t addr, uint8_t data) {
    if (addr >= 0x6000 && addr < 0x8000) {
        sram[addr & 0x1FFF] = data;
        return true;
    }
    if (addr >= 0x8000) {
        prg[addr % prg.size()] = data;
        return true;
    }
    return false;
}

bool cartridge::ppu_read(uint16_t addr, uint8_t &data) {
    if (addr <= 0x1FFF) {
        if (addr < chr.size()) {
            data = chr[addr];
            return true;
        }
    }
    return false;
}

bool cartridge::ppu_write(uint16_t addr, uint8_t data) {
    if (addr <= 0x1FFF) {
        if (chr_banks == 0 && addr < chr.size()) {
            chr[addr] = data;
            return true;
        }
    }
    return false;
}
