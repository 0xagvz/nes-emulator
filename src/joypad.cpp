#include "joypad.h"
#include <cstdio>

joypad::joypad() {
    reset();
}

joypad::~joypad() = default;

void joypad::reset() {
    state = 0x00;
    latched_state = 0x00;
    strobe = 0x00;
    read_count = 0x00;
}

void joypad::set_button_state(uint8_t button, bool pressed) {
    if (button < 8) {
        if (pressed) {
            state |= (1 << button);
        } else {
            state &= ~(1 << button);
        }

        if (strobe & 0x01) {
            latched_state = state;
        }
    }
}

uint8_t joypad::read() {
    if (strobe & 0x01) {
        return state & 0x01;
    }

    if (read_count >= 8) {
        return 0x01;
    }

    uint8_t result = (latched_state >> read_count) & 0x01;
    read_count++;

    return result;
}

void joypad::write(uint8_t data) {
    const uint8_t new_strobe = data & 0x01;
    if (new_strobe) {
        strobe = 1;
        latched_state = state;
        read_count = 0;
    } else {
        if (strobe & 0x01) {
            latched_state = state;
            read_count = 0;
        }
        strobe = 0;
    }
}
