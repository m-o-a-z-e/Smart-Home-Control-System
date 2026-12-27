#include "light.h"
#include "devices.h"

void light_init(void) {
    TRISAbits.TRISA1 = 1;
}

uint8_t light_read_percent(void) {
    return (PORTAbits.RA1 == 1) ? 99 : 0;
}

void light_control_auto(uint8_t light_pct) {
    if (light_pct < 30) {
        devices_set_lamp(1, 80);
    } else {
        devices_set_lamp(0, 0);
    }
}
