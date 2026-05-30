#include "ram.h"

ram::ram() {
    for (int i = 0; i < sizeof(memory); i++) {
        memory[i] = 0;
    }
}

uint8_t ram::read(uint16_t address) {
    return memory[address & 0x07FF];
}

void ram::write(uint16_t address, uint8_t data) {
    memory[address & 0x07FF] = data;
}