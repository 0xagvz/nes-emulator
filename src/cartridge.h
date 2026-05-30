#pragma once
#include <cstdint>
#include <vector>
#include <string>

class cartridge {
    public:
        cartridge(const std::string &file);
        ~cartridge();

        bool read(uint16_t addr, uint8_t &data);
        bool write(uint16_t addr, uint8_t data);
        bool ppu_read(uint16_t addr, uint8_t &data);
        bool ppu_write(uint16_t addr, uint8_t data);

        uint8_t nmapper = 0;
        uint8_t prg_banks = 0;
        uint8_t chr_banks = 0;
        bool vertical_mirroring = false;
    
    private:
        std::vector<uint8_t> prg;
        std::vector<uint8_t> chr;
        std::vector<uint8_t> sram;
};
