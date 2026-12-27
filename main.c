#include <xc.h>
#include <stdint.h>

#include "devices.h"
#include "temperature.h"
#include "light.h"
#include "display.h"
#include "keypad.h"
#include "timer.h"
#include "security.h"

#pragma config OSC = HS
#pragma config FCMEN = OFF
#pragma config IESO = OFF
#pragma config PWRT = ON
#pragma config BOREN = SBORDIS
#pragma config WDT = OFF
#pragma config MCLRE = ON
#pragma config LVP = OFF
#pragma config XINST = OFF

typedef enum {
    SEG7_TEMP = 0,
    SEG7_LIGHT = 1,
    SEG7_STATUS = 2
} seg7_mode_t;

static void format_status_lines(char *l1, char *l2, uint16_t temp_x10, uint8_t light_pct, uint8_t manual_mode) {
    uint16_t t_int = temp_x10 / 10U;
    uint8_t t_dec = (uint8_t)(temp_x10 % 10U);
    if (t_int > 99U) t_int = 99U;

    l1[0]  = 'T';
    l1[1]  = ':';
    l1[2]  = (char)('0' + (t_int / 10U));
    l1[3]  = (char)('0' + (t_int % 10U));
    l1[4]  = '.';
    l1[5]  = (char)('0' + t_dec);
    l1[6]  = 'C';
    l1[7]  = ' ';
    l1[8]  = 'L';
    l1[9]  = ':';
    l1[10] = (char)('0' + (light_pct / 10U));
    l1[11] = (char)('0' + (light_pct % 10U));
    l1[12] = '%';
    l1[13] = ' ';
    l1[14] = manual_mode ? 'M' : 'A';
    l1[15] = ' ';
    l1[16] = '\0';

    l2[0]  = 'F';
    l2[1]  = ':';
    l2[2]  = RLY_FAN_LAT ? '1' : '0';
    l2[3]  = ' ';
    l2[4]  = 'H';
    l2[5]  = ':';
    l2[6]  = RLY_HEAT_LAT ? '1' : '0';
    l2[7]  = ' ';
    l2[8]  = 'L';
    l2[9]  = 'M';
    l2[10] = ':';
    l2[11] = RLY_LAMP_LAT ? '1' : '0';
    l2[12] = ' ';
    l2[13] = ' ';
    l2[14] = ' ';
    l2[15] = ' ';
    l2[16] = '\0';
}

int main(void) {
    devices_init();
    temperature_init();
    light_init();
    display_init();
    keypad_init();
    security_init();
    timer_init();

    uint8_t manual_mode = 0;
    uint8_t manual_state = 0;
    seg7_mode_t seg_mode = SEG7_TEMP;

    uint16_t temp_x10 = 250;
    uint8_t light_pct = 0;
    uint8_t temp_alarm = 0;

    char line1[17];
    char line2[17];

    while (1) {
        if (devices_is_estop_pressed()) {
            devices_emergency_stop();
            seg7_set_value(0);
            lcd_show_lines("EMERGENCY STOP! ", "SYSTEM HALTED   ");
            __delay_ms(50);
            continue;
        }

        if (timer_key_flag) {
            timer_key_flag = 0;
            char key = keypad_get_key();
            if (key != 0) {
                if (key == '=') {
                    security_start_prompt();
                } else if ((key >= '0' && key <= '9') || key == '+' || key == 'C') {
                    security_handle_key(key);
                } else if (key == '/') {
                    seg_mode = (seg7_mode_t)((seg_mode + 1) % 3);
                } else if (key == '*') {
                    manual_mode = !manual_mode;
                    manual_state = 0;
                } else if (key == '-' && manual_mode) {
                    manual_state = (manual_state + 1) % 4;
                    devices_set_lamp((manual_state == 1) ? 1 : 0, 80);
                    devices_set_fan((manual_state == 2) ? 1 : 0, 80);
                    devices_set_heater((manual_state == 3) ? 1 : 0);
                }
            }
        }

        if (timer_1s_flag) {
            timer_1s_flag = 0;
            security_tick_1s();
        }

        if (timer_ui_flag) {
            timer_ui_flag = 0;

            temp_x10 = temperature_read_x10();
            light_pct = light_read_percent();

            if (!manual_mode) {
                temp_alarm = temperature_control_auto(temp_x10);
                light_control_auto(light_pct);
            } else {
                temp_alarm = (temp_x10 >= 400U) ? 1 : 0;
            }

            if (!security_is_alarm_active()) {
                devices_set_alarm(0, temp_alarm);
            }

            if (seg_mode == SEG7_TEMP) {
                seg7_set_value((uint8_t)((temp_x10 + 5U) / 10U));
            } else if (seg_mode == SEG7_LIGHT) {
                seg7_set_value(light_pct);
            } else {
                seg7_set_value(devices_get_status_code());
            }

            if (!security_is_active()) {
                format_status_lines(line1, line2, temp_x10, light_pct, manual_mode);
                lcd_show_lines(line1, line2);
            }
        }
    }
}
