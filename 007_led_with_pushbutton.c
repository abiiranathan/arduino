#ifndef F_CPU
#define F_CPU 16000000UL  // 16MHz clock speed for Uno/Nano
#endif

#include <util/delay.h>
#include "pins.h"

int main(void) {
    // Initialize pins as outputs
    PIN_OUTPUT(D13);
    PIN_OUTPUT(D12);

    // Set up push button on D2
    PIN_INPUT(D2);
    PIN_PULLUP(D2);

    while (1) {
        // LED ON while pressed
        if (PIN_READ(D2) == 0) {
            // LED 1 ON, LED 2 OFF
            PIN_HIGH(D13);
            PIN_LOW(D12);
            _delay_ms(500);

            // LED 1 OFF, LED 2 ON
            PIN_LOW(D13);
            PIN_HIGH(D12);
            _delay_ms(500);
        }
    }
}
