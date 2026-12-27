#ifndef TIMER_H
#define TIMER_H

#include <xc.h>
#include <stdint.h>

extern volatile uint8_t timer_key_flag;
extern volatile uint8_t timer_ui_flag;
extern volatile uint8_t timer_1s_flag;

void timer_init(void);

#endif
