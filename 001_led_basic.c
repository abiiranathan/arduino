/**
 * @file main.c
 * @brief Pure C blink program for ATmega328P (Arduino Uno/Nano)
 *
 * Blinks the built-in LED (PB5/Digital Pin 13) with a ~1 second period.
 * Uses no Arduino libraries - direct AVR register manipulation.
 */

#include <avr/io.h>      // for PORT, DDR, PIN register definitions
#include <util/delay.h>  // for _delay_ms()

/** LED pin on Arduino Uno/Nano (Digital Pin 13 = PB5) */
#define LED_PIN PB5

/** LED port register */
#define LED_PORT PORTB

/** LED data direction register */
#define LED_DDR DDRB

/** Delay duration in milliseconds */
#define BLINK_DELAY_MS 500

/**
 * Initializes the LED pin as output.
 */
static void led_init(void) {
    /* Set LED_PIN as output (1 = output, 0 = input) */
    LED_DDR |= (1 << LED_PIN);
}

/**
 * Turns the LED on.
 */
static inline void led_on(void) {
    LED_PORT |= (1 << LED_PIN);
}

/**
 * Turns the LED off.
 */
static inline void led_off(void) {
    LED_PORT &= ~(1 << LED_PIN);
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
