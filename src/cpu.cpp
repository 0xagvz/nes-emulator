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

uint16_t cpu::IMP() {
    return 0;
}

uint16_t cpu::IMM() {
    return pc++;
}

uint16_t cpu::ZP0() {
    return bus_ptr->read(pc++);
}

uint16_t cpu::ZPX() {
    return (bus_ptr->read(pc++) + x) & 0xFF;
}

uint16_t cpu::ZPY() {
    return (bus_ptr->read(pc++) + y) & 0xFF;
}

uint16_t cpu::ABS() {
    uint16_t low = bus_ptr->read(pc++);
    uint16_t high = bus_ptr->read(pc++);
    return (high << 8) | low;
}

uint16_t cpu::ABX() {
    uint16_t low = bus_ptr->read(pc++);
    uint16_t high = bus_ptr->read(pc++);
    return ((high << 8) | low) + x;
}

uint16_t cpu::ABY() {
    uint16_t low = bus_ptr->read(pc++);
    uint16_t high = bus_ptr->read(pc++);
    return ((high << 8) | low) + y;
}

uint16_t cpu::IND() {
    uint16_t ptr_low = bus_ptr->read(pc++);
    uint16_t ptr_high = bus_ptr->read(pc++);
    uint16_t ptr = (ptr_high << 8) | ptr_low;
    uint16_t low = bus_ptr->read(ptr);
    uint16_t high = bus_ptr->read((ptr & 0xFF00) | ((ptr + 1) & 0x00FF));
    return (high << 8) | low;
}

uint16_t cpu::IZX() {
    uint8_t ptr = (bus_ptr->read(pc++) + x) & 0xFF;
    uint16_t low = bus_ptr->read(ptr);
    uint16_t high = bus_ptr->read((ptr + 1) & 0xFF);
    return (high << 8) | low + x;
}

uint16_t cpu::IZY() {
uint8_t ptr = bus_ptr->read(pc++);
    uint16_t low = bus_ptr->read(ptr);
    uint16_t high = bus_ptr->read((ptr + 1) & 0xFF);
    return ((high << 8) | low) + y;
}

uint16_t cpu::REL() {
    return bus_ptr->read(pc++);
}