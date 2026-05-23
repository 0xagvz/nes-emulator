#include <cstdint>

class bus;

class cpu{
    public:
        cpu();
        void reset();
        void execute_instruction();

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
        
        uint16_t pc; 
        uint8_t sp;  
        uint8_t a;   
        uint8_t x;   
        uint8_t y;   
        uint8_t status; 

    private:
        bus *bus_ptr = nullptr;
};