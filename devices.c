#include "devices.h"

static uint8_t last_fan_duty = 255;
static uint8_t last_lamp_duty = 255;

void devices_init(void) {
    TRISAbits.TRISA2 = 1;

    TRISCbits.TRISC1 = 0;
    TRISCbits.TRISC2 = 0;

    PR2 = 249;
    T2CON = 0b00000110;
    CCP1CON = 0b00001100;
    CCP2CON = 0b00001100;
    CCPR1L = 0;
    CCPR2L = 0;

    TRISF = 0x00;
    LATF = 0x03;
}

static void set_ccp1_pwm(uint8_t duty_percent) {
    if (duty_percent > 100) duty_percent = 100;
    if (duty_percent == last_fan_duty) return;
    last_fan_duty = duty_percent;
    uint16_t val = (uint16_t)duty_percent * 10U;
    CCPR1L = (uint8_t)(val >> 2);
    CCP1CONbits.DC1B = (uint8_t)(val & 0x03);
}

static void set_ccp2_pwm(uint8_t duty_percent) {
    if (duty_percent > 100) duty_percent = 100;
    if (duty_percent == last_lamp_duty) return;
    last_lamp_duty = duty_percent;
    uint16_t val = (uint16_t)duty_percent * 10U;
    CCPR2L = (uint8_t)(val >> 2);
    CCP2CONbits.DC2B = (uint8_t)(val & 0x03);
}

void devices_set_fan(uint8_t state, uint8_t duty_percent) {
    RLY_FAN_LAT = state ? 1 : 0;
    set_ccp1_pwm(state ? duty_percent : 0);
}

void devices_set_heater(uint8_t state) {
    RLY_HEAT_LAT = state ? 1 : 0;
}

void devices_set_lamp(uint8_t state, uint8_t duty_percent) {
    RLY_LAMP_LAT = state ? 1 : 0;
    set_ccp2_pwm(state ? duty_percent : 0);
}

void devices_set_alarm(uint8_t buzzer_on, uint8_t led_on) {
    BUZZ_LAT = buzzer_on ? 1 : 0;
    LED_ALARM_LAT = led_on ? 1 : 0;
}

void devices_set_door_led(uint8_t state) {
    LED_DOOR_LAT = state ? 1 : 0;
}

void devices_emergency_stop(void) {
    devices_set_fan(0, 0);
    devices_set_heater(0);
    devices_set_lamp(0, 0);
    devices_set_door_led(0);
    devices_set_alarm(1, 1);
}

uint8_t devices_is_estop_pressed(void) {
    return (E_STOP_PIN == 0) ? 1 : 0;
}

uint8_t devices_get_status_code(void) {
    uint8_t code = 0;
    if (RLY_FAN_LAT)  code += 10;
    if (RLY_HEAT_LAT) code += 20;
    if (RLY_LAMP_LAT) code += 1;
    return code;
}
