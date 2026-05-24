#include "cpu.h"
#include "bus.h"

cpu::cpu(bus *b){
    bus_ptr = b;
    lookup = {{
        {"BRK",&cpu::BRK,&cpu::IMM,7}, {"ORA",&cpu::ORA,&cpu::IZX,6}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"???",&cpu::NOP,&cpu::IMP,3}, {"ORA",&cpu::ORA,&cpu::ZP0,3}, {"ASL",&cpu::ASL,&cpu::ZP0,5}, {"???",&cpu::XXX,&cpu::IMP,5}, {"PHP",&cpu::PHP,&cpu::IMP,3}, {"ORA",&cpu::ORA,&cpu::IMM,2}, {"ASL",&cpu::ASL,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::NOP,&cpu::IMP,4}, {"ORA",&cpu::ORA,&cpu::ABS,4}, {"ASL",&cpu::ASL,&cpu::ABS,6}, {"???",&cpu::XXX,&cpu::IMP,6},
        {"BPL",&cpu::BPL,&cpu::REL,2}, {"ORA",&cpu::ORA,&cpu::IZY,5}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"???",&cpu::NOP,&cpu::IMP,4}, {"ORA",&cpu::ORA,&cpu::ZPX,4}, {"ASL",&cpu::ASL,&cpu::ZPX,6}, {"???",&cpu::XXX,&cpu::IMP,6}, {"CLC",&cpu::CLC,&cpu::IMP,2}, {"ORA",&cpu::ORA,&cpu::ABY,4}, {"???",&cpu::NOP,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,7}, {"???",&cpu::NOP,&cpu::IMP,4}, {"ORA",&cpu::ORA,&cpu::ABX,4}, {"ASL",&cpu::ASL,&cpu::ABX,7}, {"???",&cpu::XXX,&cpu::IMP,7},
        {"JSR",&cpu::JSR,&cpu::ABS,6}, {"AND",&cpu::AND,&cpu::IZX,6}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"BIT",&cpu::BIT,&cpu::ZP0,3}, {"AND",&cpu::AND,&cpu::ZP0,3}, {"ROL",&cpu::ROL,&cpu::ZP0,5}, {"???",&cpu::XXX,&cpu::IMP,5}, {"PLP",&cpu::PLP,&cpu::IMP,4}, {"AND",&cpu::AND,&cpu::IMM,2}, {"ROL",&cpu::ROL,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,2}, {"BIT",&cpu::BIT,&cpu::ABS,4}, {"AND",&cpu::AND,&cpu::ABS,4}, {"ROL",&cpu::ROL,&cpu::ABS,6}, {"???",&cpu::XXX,&cpu::IMP,6},
        {"BMI",&cpu::BMI,&cpu::REL,2}, {"AND",&cpu::AND,&cpu::IZY,5}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"???",&cpu::NOP,&cpu::IMP,4}, {"AND",&cpu::AND,&cpu::ZPX,4}, {"ROL",&cpu::ROL,&cpu::ZPX,6}, {"???",&cpu::XXX,&cpu::IMP,6}, {"SEC",&cpu::SEC,&cpu::IMP,2}, {"AND",&cpu::AND,&cpu::ABY,4}, {"???",&cpu::NOP,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,7}, {"???",&cpu::NOP,&cpu::IMP,4}, {"AND",&cpu::AND,&cpu::ABX,4}, {"ROL",&cpu::ROL,&cpu::ABX,7}, {"???",&cpu::XXX,&cpu::IMP,7},
        {"RTI",&cpu::RTI,&cpu::IMP,6}, {"EOR",&cpu::EOR,&cpu::IZX,6}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"???",&cpu::NOP,&cpu::IMP,3}, {"EOR",&cpu::EOR,&cpu::ZP0,3}, {"LSR",&cpu::LSR,&cpu::ZP0,5}, {"???",&cpu::XXX,&cpu::IMP,5}, {"PHA",&cpu::PHA,&cpu::IMP,3}, {"EOR",&cpu::EOR,&cpu::IMM,2}, {"LSR",&cpu::LSR,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,2}, {"JMP",&cpu::JMP,&cpu::ABS,3}, {"EOR",&cpu::EOR,&cpu::ABS,4}, {"LSR",&cpu::LSR,&cpu::ABS,6}, {"???",&cpu::XXX,&cpu::IMP,6},
        {"BVC",&cpu::BVC,&cpu::REL,2}, {"EOR",&cpu::EOR,&cpu::IZY,5}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"???",&cpu::NOP,&cpu::IMP,4}, {"EOR",&cpu::EOR,&cpu::ZPX,4}, {"LSR",&cpu::LSR,&cpu::ZPX,6}, {"???",&cpu::XXX,&cpu::IMP,6}, {"CLI",&cpu::CLI,&cpu::IMP,2}, {"EOR",&cpu::EOR,&cpu::ABY,4}, {"???",&cpu::NOP,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,7}, {"???",&cpu::NOP,&cpu::IMP,4}, {"EOR",&cpu::EOR,&cpu::ABX,4}, {"LSR",&cpu::LSR,&cpu::ABX,7}, {"???",&cpu::XXX,&cpu::IMP,7},
        {"RTS",&cpu::RTS,&cpu::IMP,6}, {"ADC",&cpu::ADC,&cpu::IZX,6}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"???",&cpu::NOP,&cpu::IMP,3}, {"ADC",&cpu::ADC,&cpu::ZP0,3}, {"ROR",&cpu::ROR,&cpu::ZP0,5}, {"???",&cpu::XXX,&cpu::IMP,5}, {"PLA",&cpu::PLA,&cpu::IMP,4}, {"ADC",&cpu::ADC,&cpu::IMM,2}, {"ROR",&cpu::ROR,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,2}, {"JMP",&cpu::JMP,&cpu::IND,5}, {"ADC",&cpu::ADC,&cpu::ABS,4}, {"ROR",&cpu::ROR,&cpu::ABS,6}, {"???",&cpu::XXX,&cpu::IMP,6},
        {"BVS",&cpu::BVS,&cpu::REL,2}, {"ADC",&cpu::ADC,&cpu::IZY,5}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"???",&cpu::NOP,&cpu::IMP,4}, {"ADC",&cpu::ADC,&cpu::ZPX,4}, {"ROR",&cpu::ROR,&cpu::ZPX,6}, {"???",&cpu::XXX,&cpu::IMP,6}, {"SEI",&cpu::SEI,&cpu::IMP,2}, {"ADC",&cpu::ADC,&cpu::ABY,4}, {"???",&cpu::NOP,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,7}, {"???",&cpu::NOP,&cpu::IMP,4}, {"ADC",&cpu::ADC,&cpu::ABX,4}, {"ROR",&cpu::ROR,&cpu::ABX,7}, {"???",&cpu::XXX,&cpu::IMP,7},
        {"???",&cpu::NOP,&cpu::IMP,2}, {"STA",&cpu::STA,&cpu::IZX,6}, {"???",&cpu::NOP,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,6}, {"STY",&cpu::STY,&cpu::ZP0,3}, {"STA",&cpu::STA,&cpu::ZP0,3}, {"STX",&cpu::STX,&cpu::ZP0,3}, {"???",&cpu::XXX,&cpu::IMP,3}, {"DEY",&cpu::DEY,&cpu::IMP,2}, {"???",&cpu::NOP,&cpu::IMP,2}, {"TXA",&cpu::TXA,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,2}, {"STY",&cpu::STY,&cpu::ABS,4}, {"STA",&cpu::STA,&cpu::ABS,4}, {"STX",&cpu::STX,&cpu::ABS,4}, {"???",&cpu::XXX,&cpu::IMP,4},
        {"BCC",&cpu::BCC,&cpu::REL,2}, {"STA",&cpu::STA,&cpu::IZY,6}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,6}, {"STY",&cpu::STY,&cpu::ZPX,4}, {"STA",&cpu::STA,&cpu::ZPX,4}, {"STX",&cpu::STX,&cpu::ZPY,4}, {"???",&cpu::XXX,&cpu::IMP,4}, {"TYA",&cpu::TYA,&cpu::IMP,2}, {"STA",&cpu::STA,&cpu::ABY,5}, {"TXS",&cpu::TXS,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,5}, {"???",&cpu::NOP,&cpu::IMP,5}, {"STA",&cpu::STA,&cpu::ABX,5}, {"???",&cpu::XXX,&cpu::IMP,5}, {"???",&cpu::XXX,&cpu::IMP,5},
        {"LDY",&cpu::LDY,&cpu::IMM,2}, {"LDA",&cpu::LDA,&cpu::IZX,6}, {"LDX",&cpu::LDX,&cpu::IMM,2}, {"???",&cpu::XXX,&cpu::IMP,6}, {"LDY",&cpu::LDY,&cpu::ZP0,3}, {"LDA",&cpu::LDA,&cpu::ZP0,3}, {"LDX",&cpu::LDX,&cpu::ZP0,3}, {"???",&cpu::XXX,&cpu::IMP,3}, {"TAY",&cpu::TAY,&cpu::IMP,2}, {"LDA",&cpu::LDA,&cpu::IMM,2}, {"TAX",&cpu::TAX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,2}, {"LDY",&cpu::LDY,&cpu::ABS,4}, {"LDA",&cpu::LDA,&cpu::ABS,4}, {"LDX",&cpu::LDX,&cpu::ABS,4}, {"???",&cpu::XXX,&cpu::IMP,4},
        {"BCS",&cpu::BCS,&cpu::REL,2}, {"LDA",&cpu::LDA,&cpu::IZY,5}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,5}, {"LDY",&cpu::LDY,&cpu::ZPX,4}, {"LDA",&cpu::LDA,&cpu::ZPX,4}, {"LDX",&cpu::LDX,&cpu::ZPY,4}, {"???",&cpu::XXX,&cpu::IMP,4}, {"CLV",&cpu::CLV,&cpu::IMP,2}, {"LDA",&cpu::LDA,&cpu::ABY,4}, {"TSX",&cpu::TSX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,4}, {"LDY",&cpu::LDY,&cpu::ABX,4}, {"LDA",&cpu::LDA,&cpu::ABX,4}, {"LDX",&cpu::LDX,&cpu::ABY,4}, {"???",&cpu::XXX,&cpu::IMP,4},
        {"CPY",&cpu::CPY,&cpu::IMM,2}, {"CMP",&cpu::CMP,&cpu::IZX,6}, {"???",&cpu::NOP,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"CPY",&cpu::CPY,&cpu::ZP0,3}, {"CMP",&cpu::CMP,&cpu::ZP0,3}, {"DEC",&cpu::DEC,&cpu::ZP0,5}, {"???",&cpu::XXX,&cpu::IMP,5}, {"INY",&cpu::INY,&cpu::IMP,2}, {"CMP",&cpu::CMP,&cpu::IMM,2}, {"DEX",&cpu::DEX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,2}, {"CPY",&cpu::CPY,&cpu::ABS,4}, {"CMP",&cpu::CMP,&cpu::ABS,4}, {"DEC",&cpu::DEC,&cpu::ABS,6}, {"???",&cpu::XXX,&cpu::IMP,6},
        {"BNE",&cpu::BNE,&cpu::REL,2}, {"CMP",&cpu::CMP,&cpu::IZY,5}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"???",&cpu::NOP,&cpu::IMP,4}, {"CMP",&cpu::CMP,&cpu::ZPX,4}, {"DEC",&cpu::DEC,&cpu::ZPX,6}, {"???",&cpu::XXX,&cpu::IMP,6}, {"CLD",&cpu::CLD,&cpu::IMP,2}, {"CMP",&cpu::CMP,&cpu::ABY,4}, {"NOP",&cpu::NOP,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,7}, {"???",&cpu::NOP,&cpu::IMP,4}, {"CMP",&cpu::CMP,&cpu::ABX,4}, {"DEC",&cpu::DEC,&cpu::ABX,7}, {"???",&cpu::XXX,&cpu::IMP,7},
        {"CPX",&cpu::CPX,&cpu::IMM,2}, {"SBC",&cpu::SBC,&cpu::IZX,6}, {"???",&cpu::NOP,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"CPX",&cpu::CPX,&cpu::ZP0,3}, {"SBC",&cpu::SBC,&cpu::ZP0,3}, {"INC",&cpu::INC,&cpu::ZP0,5}, {"???",&cpu::XXX,&cpu::IMP,5}, {"INX",&cpu::INX,&cpu::IMP,2}, {"SBC",&cpu::SBC,&cpu::IMM,2}, {"NOP",&cpu::NOP,&cpu::IMP,2}, {"???",&cpu::SBC,&cpu::IMP,2}, {"CPX",&cpu::CPX,&cpu::ABS,4}, {"SBC",&cpu::SBC,&cpu::ABS,4}, {"INC",&cpu::INC,&cpu::ABS,6}, {"???",&cpu::XXX,&cpu::IMP,6},
        {"BEQ",&cpu::BEQ,&cpu::REL,2}, {"SBC",&cpu::SBC,&cpu::IZY,5}, {"???",&cpu::XXX,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,8}, {"???",&cpu::NOP,&cpu::IMP,4}, {"SBC",&cpu::SBC,&cpu::ZPX,4}, {"INC",&cpu::INC,&cpu::ZPX,6}, {"???",&cpu::XXX,&cpu::IMP,6}, {"SED",&cpu::SED,&cpu::IMP,2}, {"SBC",&cpu::SBC,&cpu::ABY,4}, {"NOP",&cpu::NOP,&cpu::IMP,2}, {"???",&cpu::XXX,&cpu::IMP,7}, {"???",&cpu::NOP,&cpu::IMP,4}, {"SBC",&cpu::SBC,&cpu::ABX,4}, {"INC",&cpu::INC,&cpu::ABX,7}, {"???",&cpu::XXX,&cpu::IMP,7},
    }};
}

uint8_t cpu::fetch(){
    if (lookup[opcode].function_addressing == &cpu::IMP)
        fetched = a;
    else if (lookup[opcode].function_addressing == &cpu::REL)
        fetched = (uint8_t)addr_abs;
    else
        fetched = bus_ptr->read(addr_abs);
    return fetched;
}

void cpu::nmi() {
    bus_ptr->write(0x0100 + sp, (pc >> 8) & 0x00FF);
    sp--;
    bus_ptr->write(0x0100 + sp, pc & 0x00FF);
    sp--;

    setFlag(B, 0);
    setFlag(U, 1);
    setFlag(I, 1);
    bus_ptr->write(0x0100 + sp, status);
    sp--;

    addr_abs = 0xFFFA;
    uint16_t lo = bus_ptr->read(addr_abs + 0);
    uint16_t hi = bus_ptr->read(addr_abs + 1);
    pc = (hi << 8) | lo;
}

void cpu::reset()
{
    uint16_t low = bus_ptr->read(0xFFFC);
    uint16_t high = bus_ptr->read(0xFFFD);
    pc = (high << 8) | low;
    sp = 0xFD;
    a = x = y = 0x00;
    status = 0x00 | (1 << 5);
}

void cpu::execute_instruction()
{
    opcode = bus_ptr->read(pc);
    pc++;
    extra_cycles = 0;
    uint8_t additional_cycle1 = (this->*lookup[opcode].function_addressing)();
    uint8_t additional_cycle2 = (this->*lookup[opcode].function_instruction)();
    extra_cycles += (additional_cycle1 & additional_cycle2);
    last_cycles = lookup[opcode].cycles + extra_cycles;
}

uint8_t cpu::getFlag(FLAGS f)
{
    return ((status & f) > 0) ? 1 : 0;
}

void cpu::setFlag(FLAGS f, bool v)
{
    if (v)
        status |= f;
    else
        status &= ~f;
}

// Opcodes stub
// Sabras vos lo que me costo escribir todo esto ajsjkajkda
uint16_t cpu::ADC() { 
    fetch();
    
    uint16_t temp = a + fetched + getFlag(C);
    setFlag(C, temp > 0xFF);
    setFlag(Z, (temp & 0x00FF) == 0);
    setFlag(V, (~(a ^ fetched) & (a ^ temp)) & 0x80);
    setFlag(N, temp & 0x80);
    a = temp & 0x00FF;
    return 1;
}

uint16_t cpu::AND() {
    fetch();

    a = a & fetched;
	setFlag(Z, a == 0x00);
	setFlag(N, a & 0x80);
	return 1;
}

uint16_t cpu::ASL() { 
    fetch();

    setFlag(C, fetched & 0x80);
    uint16_t temp = (uint16_t)fetched << 1;
    setFlag(Z, (temp & 0x00FF) == 0x00);
    setFlag(N, temp & 0x80);
    if (lookup[opcode].function_addressing == &cpu::IMP)
        a = temp & 0x00FF;
    else
        bus_ptr->write(addr_abs, temp & 0x00FF);
    return 0;
}

uint16_t cpu::BCC() { 
    if (getFlag(C) == 0) {
        uint16_t old_pc = pc;
        pc += addr_rel;
        extra_cycles++;
        if ((old_pc & 0xFF00) != (pc & 0xFF00)) {
            extra_cycles++;
        }
    }
    return 0;
}

uint16_t cpu::BCS() { 
    if (getFlag(C) == 1) {
        uint16_t old_pc = pc;
        pc += addr_rel;
        extra_cycles++;
        if ((old_pc & 0xFF00) != (pc & 0xFF00)) {
            extra_cycles++;
        }
    }
    return 0;
}

uint16_t cpu::BEQ() { 
    if (getFlag(Z) == 1) {
        uint16_t old_pc = pc;
        pc += addr_rel;
        extra_cycles++;
        if ((old_pc & 0xFF00) != (pc & 0xFF00)) {
            extra_cycles++;
        }
    }
    return 0;
}

uint16_t cpu::BIT() { 
    fetch();
    uint8_t temp = a & fetched;
    setFlag(Z, temp == 0x00);
    setFlag(V, fetched & (1 << 6));
    setFlag(N, fetched & (1 << 7));
    return 0;
}

uint16_t cpu::BMI() { 
    if (getFlag(N) == 1) {
        uint16_t old_pc = pc;
        pc += addr_rel;
        extra_cycles++;
        if ((old_pc & 0xFF00) != (pc & 0xFF00)) {
            extra_cycles++;
        }
    }
    return 0;
}

uint16_t cpu::BNE() { 
    if (getFlag(Z) == 0) {
        uint16_t old_pc = pc;
        pc += addr_rel;
        extra_cycles++;
        if ((old_pc & 0xFF00) != (pc & 0xFF00)) {
            extra_cycles++;
        }
    }
    return 0;
}

uint16_t cpu::BPL() { 
    if (getFlag(N) == 0) {
        uint16_t old_pc = pc;
        pc += addr_rel;
        extra_cycles++;
        if ((old_pc & 0xFF00) != (pc & 0xFF00)) {
            extra_cycles++;
        }
    }
    return 0;
}

uint16_t cpu::BRK() { 
    pc++;
    bus_ptr->write(0x0100 + sp, (pc >> 8) & 0xFF);
    sp --;
    bus_ptr->write(0x0100 + sp, pc & 0xFF); 
    sp --;
    bus_ptr->write(0x0100 + sp, status | B | U);
    sp --;
    setFlag(I, true);
    uint16_t lo = bus_ptr->read(0xFFFE);
    uint16_t hi = bus_ptr->read(0xFFFF);
    pc = (hi << 8) | lo;
    return 1;
}

uint16_t cpu::BVC() { 
    if (getFlag(V) == 0) {
        uint16_t old_pc = pc;
        pc += addr_rel;
        extra_cycles++;
        if ((old_pc & 0xFF00) != (pc & 0xFF00)) {
            extra_cycles++;
        }
    }
    return 0;
}

uint16_t cpu::BVS() { 
    if (getFlag(V) == 1) {
        uint16_t old_pc = pc;
        pc += addr_rel;
        extra_cycles++;
        if ((old_pc & 0xFF00) != (pc & 0xFF00)) {
            extra_cycles++;
        }
    }
    return 0;
}

uint16_t cpu::CLC() { 
    setFlag(C, false);
    return 1;
}

uint16_t cpu::CLD() { 
    setFlag(D, false);
    return 1;
}

uint16_t cpu::CLI() { 
    setFlag(I, false);
    return 1;
}

uint16_t cpu::CLV() { 
    setFlag(V, false);
    return 1;
}

uint16_t cpu::CMP() { 
    fetch();
    uint16_t temp = (uint16_t)a - (uint16_t)fetched;
    setFlag(C, a >= fetched);
    setFlag(Z, (temp & 0x00FF) == 0x0000);
    setFlag(N, temp & 0x0080);
    return 0;
}
uint16_t cpu::CPX() { 
    fetch();
    uint16_t temp = (uint16_t)x - (uint16_t)fetched;
    setFlag(C, x >= fetched);
    setFlag(Z, (temp & 0x00FF) == 0x0000);
    setFlag(N, temp & 0x0080);
    return 0;
}

uint16_t cpu::CPY() { 
    fetch();
    uint16_t temp = (uint16_t)y - (uint16_t)fetched;
    setFlag(C, y >= fetched);
    setFlag(Z, (temp & 0x00FF) == 0x0000);
    setFlag(N, temp & 0x0080);
    return 0;
}

uint16_t cpu::DEC() { 
    fetch();
    uint8_t temp = fetched - 1;
    bus_ptr->write(addr_abs, temp);
    setFlag(Z, temp == 0x00);
    setFlag(N, temp & 0x80);
    return 0;
}

uint16_t cpu::DEX() {
    x -= 1;
    setFlag(Z, x == 0x00);
    setFlag(N, x & 0x80);
    return 1;
}

uint16_t cpu::DEY() { 
    y -= 1;
    setFlag(Z, y == 0x00);
    setFlag(N, y & 0x80);
    return 1;
}

uint16_t cpu::EOR() { 
    fetch();
    
    a = a ^ fetched;
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 1;
}

uint16_t cpu::INC() { 
    fetch();
    uint8_t temp = fetched + 1;
    bus_ptr->write(addr_abs, temp);
    setFlag(Z, temp == 0x00);
    setFlag(N, temp & 0x80);
    return 0;
}

uint16_t cpu::INX() { 
    x += 1;
    setFlag(Z, x == 0x00);
    setFlag(N, x & 0x80);
    return 1;
}

uint16_t cpu::INY() { 
    y += 1;
    setFlag(Z, y == 0x00);
    setFlag(N, y & 0x80);
    return 1;
}

uint16_t cpu::JMP() { 
    pc = addr_abs;
    return 0;
}

uint16_t cpu::JSR() { 
    fetch();

    pc -= 1;
    bus_ptr->write(0x0100 + sp, (pc >> 8) & 0xFF);
    sp --;
    bus_ptr->write(0x0100 + sp, pc & 0xFF); 
    sp --;
    pc = addr_abs;
    return 1;
}

uint16_t cpu::LDA() { 
    fetch();

    a = fetched;
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 1;
}

uint16_t cpu::LDX() { 
    fetch();

    x = fetched;
    setFlag(Z, x == 0x00);
    setFlag(N, x & 0x80);
    return 1;
}

uint16_t cpu::LDY() { 
    fetch();

    y = fetched;
    setFlag(Z, y == 0x00);
    setFlag(N, y & 0x80);
    return 1;
}

uint16_t cpu::LSR() { 
    fetch();

    setFlag(C, fetched & 0x01);
    uint8_t temp = fetched >> 1;
    setFlag(Z, temp == 0x00);
    setFlag(N, 0);
    if (lookup[opcode].function_addressing == &cpu::IMP)
        a = temp;
    else
        bus_ptr->write(addr_abs, temp);
    return 0;
}

uint16_t cpu::NOP() { 
    return 0;
}

uint16_t cpu::ORA() { 
    fetch();
    a = a | fetched;
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 1;
}

uint16_t cpu::PHA() { 
    bus_ptr->write(0x0100 + sp, a);
    sp --;
    return 1;
}

uint16_t cpu::PHP() { 
    bus_ptr->write(0x0100 + sp, status | B | U);
    sp --;
    return 1;
}

uint16_t cpu::PLA() { 
    sp ++;
    a = bus_ptr->read(0x0100 + sp);
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 1;
}

uint16_t cpu::PLP() { 
    sp ++;
    status = bus_ptr->read(0x0100 + sp);
    return 1;
}

uint16_t cpu::ROL() { 
    fetch();
    
    uint8_t old_c = getFlag(C);
    setFlag(C, fetched & 0x80);
    uint16_t temp = ((uint16_t)fetched << 1) | old_c;
    setFlag(Z, (temp & 0x00FF) == 0x00);
    setFlag(N, temp & 0x80);
    if (lookup[opcode].function_addressing == &cpu::IMP)
        a = temp & 0xFF;
    else
        bus_ptr->write(addr_abs, temp & 0xFF);
    return 0;
}

uint16_t cpu::ROR() { 
    fetch();
    
    uint8_t old_c = getFlag(C);
    setFlag(C, fetched & 0x01);
    uint16_t temp = (fetched >> 1) | ((uint16_t)old_c << 7);
    setFlag(Z, (temp & 0x00FF) == 0x00);
    setFlag(N, temp & 0x80);
    if (lookup[opcode].function_addressing == &cpu::IMP)
        a = temp & 0xFF;
    else
        bus_ptr->write(addr_abs, temp & 0xFF);
    return 0;
}

uint16_t cpu::RTI() { 
    sp++;
    status = bus_ptr->read(0x0100 + sp);
    sp++;
    pc = bus_ptr->read(0x0100 + sp);
    sp++;
    pc |= bus_ptr->read(0x0100 + sp) << 8;
    return 1;
}

uint16_t cpu::RTS() { 
    sp ++;
    pc = bus_ptr->read(0x0100 + sp);
    sp ++;
    pc |= bus_ptr->read(0x0100 + sp) << 8;
    pc ++;
    return 1;
}

uint16_t cpu::SBC() { 
    fetch();

    uint16_t value = ((uint16_t)fetched) ^ 0x00FF;
    uint16_t temp = (uint16_t)a + value + (uint16_t)getFlag(C);
    setFlag(C, temp & 0xFF00);
    setFlag(Z, (temp & 0x00FF) == 0x00);
    setFlag(V, (temp ^ (uint16_t)a) & (temp ^ value) & 0x0080);
    setFlag(N, temp & 0x0080);
    a = temp & 0x00FF;
    return 1;
}

uint16_t cpu::SEC() {
    setFlag(C, 1);
    return 1;
}

uint16_t cpu::SED() { 
    setFlag(D, 1);
    return 1;
}

uint16_t cpu::SEI() { 
    setFlag(I, 1);
    return 1;
}

uint16_t cpu::STA() { 
    bus_ptr->write(addr_abs, a);
    return 0;
}

uint16_t cpu::STX() { 
    bus_ptr->write(addr_abs, x);
    return 0;
}
uint16_t cpu::STY() { 
    bus_ptr->write(addr_abs, y);
    return 0;
}
uint16_t cpu::TAX() { 
    x = a;
    setFlag(Z, x == 0x00);
    setFlag(N, x & 0x80);
    return 0;
}
uint16_t cpu::TAY() { 
    y = a;
    setFlag(Z, y == 0x00);
    setFlag(N, y & 0x80);
    return 0;
}
uint16_t cpu::TSX() { 
    x = sp;
    setFlag(Z, x == 0x00);
    setFlag(N, x & 0x80);
    return 0;
}
uint16_t cpu::TXA() { 
    a = x;
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 0;
}
uint16_t cpu::TXS() { 
    sp = x;
    return 0;
}

uint16_t cpu::TYA() { 
    a = y;
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 0;
}

uint16_t cpu::XXX() { return 0; }

uint16_t cpu::IMP() { return 0; }
uint16_t cpu::IMM() { addr_abs = pc++; return 0; }
uint16_t cpu::ZP0() { addr_abs = bus_ptr->read(pc++); return 0; }
uint16_t cpu::ZPX() { addr_abs = (bus_ptr->read(pc++) + x) & 0xFF; return 0; }
uint16_t cpu::ZPY() { addr_abs = (bus_ptr->read(pc++) + y) & 0xFF; return 0; }

uint16_t cpu::ABS()
{
    uint16_t low = bus_ptr->read(pc++);
    uint16_t high = bus_ptr->read(pc++);
    addr_abs = (high << 8) | low;
    return 0;
}
uint16_t cpu::ABX()
{
    uint16_t low = bus_ptr->read(pc++);
    uint16_t high = bus_ptr->read(pc++);
    addr_abs = ((high << 8) | low) + x;
    return (addr_abs & 0xFF00) != (high << 8);
}
uint16_t cpu::ABY()
{
    uint16_t low = bus_ptr->read(pc++);
    uint16_t high = bus_ptr->read(pc++);
    addr_abs = ((high << 8) | low) + y;
    return (addr_abs & 0xFF00) != (high << 8);
}
uint16_t cpu::IND()
{
    uint16_t ptr_low = bus_ptr->read(pc++);
    uint16_t ptr_high = bus_ptr->read(pc++);
    uint16_t ptr = (ptr_high << 8) | ptr_low;
    uint16_t low = bus_ptr->read(ptr);
    uint16_t high = bus_ptr->read((ptr & 0xFF00) | ((ptr + 1) & 0x00FF));
    addr_abs = (high << 8) | low;
    return 0;
}
uint16_t cpu::IZX()
{
    uint8_t ptr = (bus_ptr->read(pc++) + x) & 0xFF;
    uint16_t low = bus_ptr->read(ptr);
    uint16_t high = bus_ptr->read((ptr + 1) & 0xFF);
    addr_abs = (high << 8) | low;
    return 0;
}
uint16_t cpu::IZY()
{
    uint8_t ptr = bus_ptr->read(pc++);
    uint16_t low = bus_ptr->read(ptr);
    uint16_t high = bus_ptr->read((ptr + 1) & 0xFF);
    addr_abs = ((high << 8) | low) + y;
    return (addr_abs & 0xFF00) != (high << 8);
}
uint16_t cpu::REL() {
    addr_rel = bus_ptr->read(pc++);
    if (addr_rel & 0x80) {
        addr_rel |= 0xFF00;
    }
    return 0;
}
