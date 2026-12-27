#ifndef LIGHT_H
#define LIGHT_H

#include <xc.h>
#include <stdint.h>

void light_init(void);
uint8_t light_read_percent(void);
void light_control_auto(uint8_t light_pct);

#endif
