#ifndef KEYPAD_H
#define KEYPAD_H

#include <xc.h>
#include <stdint.h>

void keypad_init(void);
char keypad_get_key(void);

#endif
