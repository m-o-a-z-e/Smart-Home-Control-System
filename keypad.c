#include "keypad.h"
#include "devices.h"

static const char keypad_map[4][4] = {
    {'7', '8', '9', '/'},
    {'4', '5', '6', '*'},
    {'1', '2', '3', '-'},
    {'C', '0', '=', '+'}
};

static char last_key = 0;

void keypad_init(void) {
    TRISB = 0xF0;
    INTCON2bits.RBPU = 0;
    LATB = 0xFF;
}

char keypad_get_key(void) {
    const uint8_t row_masks[4] = {
        0b11111110,
        0b11111101,
        0b11111011,
        0b11110111
    };

    char detected = 0;

    for (uint8_t r = 0; r < 4; r++) {
        LATB = (LATB & 0xF0) | (row_masks[r] & 0x0F);
        __delay_us(10);

        uint8_t cols = PORTB & 0xF0;
        if (cols != 0xF0) {
            for (uint8_t c = 0; c < 4; c++) {
                if ((cols & (1U << (4 + c))) == 0) {
                    detected = keypad_map[r][c];
                    break;
                }
            }
            if (detected != 0) break;
        }
    }

    LATB = 0xFF;

    if (detected != 0 && detected != last_key) {
        last_key = detected;
        return detected;
    } else if (detected == 0) {
        last_key = 0;
    }

    return 0;
}
