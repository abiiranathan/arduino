#include <util/delay.h>
#include "pins.h"

void manual_pwm(int duty_cycle) {
    PIN_HIGH(D13);
    for (int i = 0; i < duty_cycle; i++)
        _delay_us(10);

    PIN_LOW(D13);
    for (int i = 0; i < (100 - duty_cycle); i++)
        _delay_us(10);
}

int main(void) {
    PIN_OUTPUT(D13);

    while (1) {
        // Fade Up
        for (int brightness = 0; brightness < 100; brightness++) {
            for (int repeat = 0; repeat < 10; repeat++)
                manual_pwm(brightness);
        }

        // Fade Down
        for (int brightness = 100; brightness > 0; brightness--) {
            for (int repeat = 0; repeat < 10; repeat++)
                manual_pwm(brightness);
        }
    }
}
