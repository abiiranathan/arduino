#include <util/delay.h>
#include "pins.h"

int main(void) {
    // Initialize the row
    PIN_OUTPUT(D8);
    PIN_OUTPUT(D9);
    PIN_OUTPUT(D10);
    PIN_OUTPUT(D11);

    while (1) {
        // Scan Forward
        // clang-format off
        PIN_HIGH(D8);  _delay_ms(500); PIN_LOW(D8);
        PIN_HIGH(D9);  _delay_ms(500); PIN_LOW(D9);
        PIN_HIGH(D10); _delay_ms(500); PIN_LOW(D10);
        PIN_HIGH(D11); _delay_ms(500); PIN_LOW(D11);
        
        // Scan Backward
        PIN_HIGH(D10); _delay_ms(500); PIN_LOW(D10);
        PIN_HIGH(D9);  _delay_ms(500); PIN_LOW(D9);

        // clang-format on

        // PIN_HIGH(D8);
        // PIN_HIGH(D9);
        // PIN_HIGH(D10);
        // PIN_HIGH(D11);
        // // Scan Backw
        // PIN_HIGH(D10);
        // PIN_HIGH(D9);
    }
}
