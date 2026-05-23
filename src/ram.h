#include <cstdint>

class ram {
    public:
        ram();
        uint8_t read(uint16_t address);
        void write(uint16_t address, uint8_t data);
    private:
        uint8_t memory[0x2000]; // 8KB RAM
};