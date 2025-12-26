#include <util/delay.h>
#include "pins.h"

int main(void) {
    PIN_OUTPUT(D13);

    // Setup Button on D2
    PIN_INPUT(D2);
    PIN_PULLUP(D2);  // Pin is HIGH until button is pressed

    while (1) {
        // PIN_READ returns 0 when the button connects D2 to GND
        if (PIN_READ(D2) == 0) {
            PIN_HIGH(D13);  // LED ON while pressed
        } else {
            PIN_LOW(D13);  // LED OFF otherwise
        }
    }
}
