#include "cpu.h"
#include "bus.h"

cpu::cpu() {
    reset();
}

void cpu::reset() {
    pc = 0x0000;
    sp = 0xFD;
    a = 0x00;
    x = 0x00;
    y = 0x00;
    status = 0x00 | (1 << 5);
}

