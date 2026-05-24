#pragma once
#include <cstdint>
#include "cartridge.h"
#include "ppu.h"
#include "cpu.h"

class bus {
    public:
    bus() {
        cpu_instance.ConnectBus(this);
    }
    
    uint8_t write(uint16_t ram_address, uint8_t data);
    uint8_t read(uint16_t ram_address);

    cartridge *cart = nullptr;
    ppu ppu_instance;
    cpu cpu_instance{this};
};