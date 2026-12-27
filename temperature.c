#include "temperature.h"
#include "devices.h"

void temperature_init(void) {
    TRISAbits.TRISA0 = 1;
    ADCON1 = 0x0E;
    ADCON2 = 0x92;
    ADCON0bits.ADON = 1;
}

uint16_t temperature_read_x10(void) {
    ADCON0bits.CHS = 0;
    __delay_us(15);
    ADCON0bits.GO = 1;
    while (ADCON0bits.GO);
    uint16_t raw = ((uint16_t)ADRESH << 8) | ADRESL;
    return (uint16_t)(((uint32_t)raw * 5000UL) / 1023UL);
}

uint8_t temperature_control_auto(uint16_t temp_x10) {
    if (temp_x10 > 300U) {
        uint16_t diff = (temp_x10 - 300U) / 2U;
        uint8_t duty = (diff > 100U) ? 100U : (uint8_t)diff;
        if (duty < 30U) duty = 30U;
        devices_set_fan(1, duty);
        devices_set_heater(0);
        return (temp_x10 >= 400U) ? 1 : 0;
    } else if (temp_x10 < 200U) {
        devices_set_heater(1);
        devices_set_fan(0, 0);
        return 0;
    } else {
        devices_set_fan(0, 0);
        devices_set_heater(0);
        return 0;
    }
}
