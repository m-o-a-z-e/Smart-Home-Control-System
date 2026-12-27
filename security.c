#include "security.h"
#include "devices.h"
#include "display.h"
#include <string.h>

static char entered_pass[5] = "";
static uint8_t pass_idx = 0;
static uint8_t wrong_attempts = 0;
static uint8_t prompt_active = 0;
static uint8_t lockout_seconds = 0;
static uint8_t door_open_seconds = 0;

static void servo_pulse_open(void) {
    for (uint8_t i = 0; i < 10; i++) {
        SERVO_LAT = 1;
        __delay_us(2000);
        SERVO_LAT = 0;
        __delay_ms(18);
    }
}

static void servo_pulse_close(void) {
    for (uint8_t i = 0; i < 10; i++) {
        SERVO_LAT = 1;
        __delay_us(1000);
        SERVO_LAT = 0;
        __delay_ms(19);
    }
}

static void show_password_screen(void) {
    char stars[17] = "PASS:           ";
    for (uint8_t i = 0; i < pass_idx && i < 4; i++) {
        stars[6 + i] = '*';
    }
    lcd_show_lines("Enter Password: ", stars);
}

void security_init(void) {
    TRISDbits.TRISD6 = 0;
    SERVO_LAT = 0;
    pass_idx = 0;
    entered_pass[0] = '\0';
    wrong_attempts = 0;
    prompt_active = 0;
    lockout_seconds = 0;
    door_open_seconds = 0;
}

void security_start_prompt(void) {
    if (lockout_seconds > 0) return;
    pass_idx = 0;
    entered_pass[0] = '\0';
    prompt_active = 1;
    show_password_screen();
}

void security_handle_key(char key) {
    if (lockout_seconds > 0) return;

    if (key >= '0' && key <= '9') {
        prompt_active = 1;
        if (pass_idx < 4) {
            entered_pass[pass_idx++] = key;
            entered_pass[pass_idx] = '\0';
        }
        show_password_screen();
    } else if (key == 'C') {
        pass_idx = 0;
        entered_pass[0] = '\0';
        prompt_active = 0;
    } else if (key == '+') {
        if (!prompt_active) return;

        if (strcmp(entered_pass, DOOR_PASSWORD) == 0) {
            wrong_attempts = 0;
            devices_set_door_led(1);
            lcd_show_lines("Access Granted  ", "Welcome!        ");
            servo_pulse_open();
            door_open_seconds = 3;
            prompt_active = 0;
        } else {
            wrong_attempts++;
            if (wrong_attempts >= 3) {
                lockout_seconds = 5;
                wrong_attempts = 0;
                devices_set_alarm(1, 1);
                lcd_show_lines("Access Denied!  ", "LOCKED: 5s      ");
            } else {
                lcd_show_lines("Access Denied   ", "Try Again       ");
                devices_set_alarm(1, 1);
                __delay_ms(250);
                devices_set_alarm(0, 0);
            }
            prompt_active = 0;
        }
        pass_idx = 0;
        entered_pass[0] = '\0';
    }
}

void security_tick_1s(void) {
    if (door_open_seconds > 0) {
        door_open_seconds--;
        if (door_open_seconds == 0) {
            servo_pulse_close();
            devices_set_door_led(0);
        }
    }

    if (lockout_seconds > 0) {
        lockout_seconds--;
        if (lockout_seconds > 0) {
            char buf[17] = "LOCKED: 0s      ";
            buf[8] = (char)('0' + lockout_seconds);
            lcd_show_lines("Access Denied!  ", buf);
        } else {
            devices_set_alarm(0, 0);
        }
    }
}

uint8_t security_is_active(void) {
    return (prompt_active || lockout_seconds > 0 || door_open_seconds > 0) ? 1 : 0;
}

uint8_t security_is_alarm_active(void) {
    return (lockout_seconds > 0) ? 1 : 0;
}
