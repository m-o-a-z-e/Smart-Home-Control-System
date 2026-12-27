#include "timer.h"
#include "display.h"

volatile uint8_t timer_key_flag = 0;
volatile uint8_t timer_ui_flag = 0;
volatile uint8_t timer_1s_flag = 0;

static volatile uint8_t key_counter = 0;
static volatile uint8_t ui_counter = 0;
static volatile uint8_t sec_counter = 0;

void timer_init(void) {
    T0CON = 0b11000110;
    TMR0L = 100;

    INTCONbits.TMR0IF = 0;
    INTCONbits.TMR0IE = 1;
    INTCONbits.GIE = 1;
}

void __interrupt() isr(void) {
    if (INTCONbits.TMR0IF) {
        INTCONbits.TMR0IF = 0;
        TMR0L = 100;

        seg7_refresh_isr();

        key_counter++;
        if (key_counter >= 5) {
            key_counter = 0;
            timer_key_flag = 1;
        }

        ui_counter++;
        if (ui_counter >= 20) {
            ui_counter = 0;
            timer_ui_flag = 1;
        }

        sec_counter++;
        if (sec_counter >= 100) {
            sec_counter = 0;
            timer_1s_flag = 1;
        }
    }
}
