#pragma once
#include <cstdint>

class bus {
public:
    uint8_t write(uint16_t ram_address, uint8_t data);
    uint8_t read(uint16_t ram_address);
};