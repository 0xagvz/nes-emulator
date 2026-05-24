#pragma once
#include <cstdint>
#include <string>
#include <vector>

class cartridge{
    public:
        cartridge(const std::string &file);
        ~cartridge();

        bool read(uint16_t addr, uint8_t &data);
        bool write(uint16_t addr, uint8_t data);

        bool ppu_read(uint16_t addr, uint8_t &data);
        bool ppu_write(uint16_t addr, uint8_t data);

        std::vector<uint8_t> prg; // 32KB of PRG
        std::vector<uint8_t> chr; // 8KB of CHR

        uint8_t prg_banks;
        uint8_t chr_banks;
        uint8_t nmapper; 
        bool vertical_mirroring;
};
