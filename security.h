#ifndef SECURITY_H
#define SECURITY_H

#include <xc.h>
#include <stdint.h>

#define DOOR_PASSWORD   "1234"
#define SERVO_LAT       LATDbits.LATD6

void security_init(void);
void security_start_prompt(void);
void security_handle_key(char key);
void security_tick_1s(void);
uint8_t security_is_active(void);
uint8_t security_is_alarm_active(void);

#endif
