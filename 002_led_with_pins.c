/**
 * @file main.c
 * @brief Pure C blink program for ATmega328P (Arduino Uno/Nano)
 *
 * Blinks the built-in LED (Digital Pin 13) with a ~1 second period.
 * Uses no Arduino libraries - direct AVR register manipulation with
 * human-readable pin names from pins.h.
 */

#include <util/delay.h>  // for _delay_ms()
#include "pins.h"        // for Arduino pin definitions

/** Delay duration in milliseconds */
#define BLINK_DELAY_MS 500

/**
 * Initializes the LED pin as output.
 */
static void led_init(void) {
    /* Set built-in LED (D13) as output */
    PIN_OUTPUT(LED_BUILTIN);
}

/**
 * Turns the LED on.
 */
static inline void led_on(void) {
    PIN_HIGH(LED_BUILTIN);
}

/**
 * Turns the LED off.
 */
static inline void led_off(void) {
    PIN_LOW(LED_BUILTIN);
}

/**
 * Main program entry point.
 * @return Never returns (infinite loop).
 */
int main(void) {
    /* Initialize hardware */
    led_init();

    /* Main blink loop */
    while (1) {
        led_on();
        _delay_ms(BLINK_DELAY_MS);

        led_off();
        _delay_ms(BLINK_DELAY_MS);
    }

    return 0; /* Never reached */
}
