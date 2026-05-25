#pragma once
#include <cstdint>

class joypad{
    public:
        enum Button : uint8_t {
            A = 0,
            B = 1,
            Select = 2,
            Start = 3,
            Up = 4,
            Down = 5,
            Left = 6,
            Right = 7
        };

        joypad();
        ~joypad();

        void set_button_state(uint8_t button, bool pressed);
        uint8_t read();
        void write(uint8_t data);
        void reset();

    private:
        uint8_t state = 0x00;
        uint8_t latched_state = 0x00;
        uint8_t strobe = 0x00;
        uint8_t read_count = 0x00;

};
