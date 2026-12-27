#ifndef TEMPERATURE_H
#define TEMPERATURE_H

#include <xc.h>
#include <stdint.h>

void temperature_init(void);
uint16_t temperature_read_x10(void);
uint8_t temperature_control_auto(uint16_t temp_x10);

#endif
