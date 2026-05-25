#pragma once
#include <cstdint>
#include <array>
#include <string>

class bus;

class cpu{
    public:

        uint8_t fetch();
        uint8_t fetched; 
        struct opsec
        {
            std::string name;
            uint16_t (cpu::*function_instruction)();
            uint16_t (cpu::*function_addressing)();
            uint8_t cycles;
        };

        std::array<opsec, 256> lookup;
        
        cpu(bus *bus_ptr);
        void reset();
        void execute_instruction();
        
        void nmi();

        void ConnectBus(bus *n) { bus_ptr = n; }

        // Addressing modes
        uint16_t IMP(); // Implied
        uint16_t IMM(); // Immediate
        uint16_t ZP0(); // Zero Page
        uint16_t ZPX(); // Zero Page, X
        uint16_t ZPY(); // Zero Page, Y
        uint16_t ABS(); // Absolute
        uint16_t ABX(); // Absolute, X
        uint16_t ABY(); // Absolute, Y
        uint16_t IND(); // Indirect
        uint16_t IZX(); // Indirect, X
        uint16_t IZY(); // Indirect, Y
        uint16_t REL(); // Relative

        // Opcodes
        uint16_t ADC(); uint16_t AND(); uint16_t ASL(); uint16_t BCC();
        uint16_t BCS(); uint16_t BEQ(); uint16_t BIT(); uint16_t BMI();
        uint16_t BNE(); uint16_t BPL(); uint16_t BRK(); uint16_t BVC();
        uint16_t BVS(); uint16_t CLC(); uint16_t CLD(); uint16_t CLI();
        uint16_t CLV(); uint16_t CMP(); uint16_t CPX(); uint16_t CPY();
        uint16_t DEC(); uint16_t DEX(); uint16_t DEY(); uint16_t EOR();
        uint16_t INC(); uint16_t INX(); uint16_t INY(); uint16_t JMP();
        uint16_t JSR(); uint16_t LDA(); uint16_t LDX(); uint16_t LDY();
        uint16_t LSR(); uint16_t NOP(); uint16_t ORA(); uint16_t PHA();
        uint16_t PHP(); uint16_t PLA(); uint16_t PLP(); uint16_t ROL();
        uint16_t ROR(); uint16_t RTI(); uint16_t RTS(); uint16_t SBC();
        uint16_t SEC(); uint16_t SED(); uint16_t SEI(); uint16_t STA();
        uint16_t STX(); uint16_t STY(); uint16_t TAX(); uint16_t TAY();
        uint16_t TSX(); uint16_t TXA(); uint16_t TXS(); uint16_t TYA();
        uint16_t XXX();
        
        uint16_t LAX(); uint16_t SAX(); uint16_t SLO(); uint16_t RLA();
        uint16_t SRE(); uint16_t RRA(); uint16_t DCP(); uint16_t ISC();
        uint16_t ALR(); uint16_t ANC(); uint16_t ANE(); uint16_t ARR();
        uint16_t AXS(); uint16_t LAS(); uint16_t TAS(); uint16_t KIL();
        
        // Registers
        uint8_t opcode;
        uint8_t last_cycles = 0;
        uint8_t extra_cycles = 0;
        uint16_t pc; 
        uint8_t sp;  
        uint8_t a;   
        uint8_t x;   
        uint8_t y;   
        uint8_t status; 
        uint16_t addr_abs;
        uint16_t addr_rel;

        // Flags

        enum FLAGS {
            C = (1 << 0), // Carry
            Z = (1 << 1), // Zero
            I = (1 << 2), // Interrupt Disable
            D = (1 << 3), // Decimal Mode
            B = (1 << 4), // Break
            U = (1 << 5), // Unused
            V = (1 << 6), // Overflow
            N = (1 << 7)  // Negative
        };

        uint8_t getFlag(FLAGS f);
        void setFlag(FLAGS f, bool v);

    private:
        bus *bus_ptr = nullptr;
};
