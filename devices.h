#ifndef DEVICES_H
#define DEVICES_H

#include <xc.h>
#include <stdint.h>

#define _XTAL_FREQ 8000000UL

#define E_STOP_PIN      PORTAbits.RA2

#define RLY_FAN_LAT     LATFbits.LATF2
#define RLY_HEAT_LAT    LATFbits.LATF3
#define RLY_LAMP_LAT    LATFbits.LATF4
#define BUZZ_LAT        LATFbits.LATF5
#define LED_ALARM_LAT   LATFbits.LATF6
#define LED_DOOR_LAT    LATFbits.LATF7

void devices_init(void);
void devices_set_fan(uint8_t state, uint8_t duty_percent);
void devices_set_heater(uint8_t state);
void devices_set_lamp(uint8_t state, uint8_t duty_percent);
void devices_set_alarm(uint8_t buzzer_on, uint8_t led_on);
void devices_set_door_led(uint8_t state);
void devices_emergency_stop(void);
uint8_t devices_is_estop_pressed(void);
uint8_t devices_get_status_code(void);

#endif
