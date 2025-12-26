/**
 * @file main.c
 * @brief Software PWM LED brightness control using potentiometer
 *
 * HARDWARE SETUP:
 * - LED on D12
 * - Potentiometer connected to A0:
 *   * Left pin → GND
 *   * Middle pin (wiper) → A0
 *   * Right pin → 5V
 *
 * OPERATION:
 * Reads potentiometer position from A0 (0-1023) and uses it to control
 * LED brightness via software PWM (0-100% duty cycle).
 *
 * Turn the potentiometer:
 * - Fully counter-clockwise → LED off (0V at A0)
 * - Fully clockwise → LED full brightness (5V at A0)
 */

#include <util/delay.h>  // for _delay_us()
#include "adc.h"         // for ADC functions
#include "pins.h"        // for pin definitions

/**
 * Generates one PWM cycle with specified duty cycle.
 * Total cycle time: 1000 μs (1 ms) → PWM frequency: 1 kHz
 *
 * @param duty_cycle PWM duty cycle (0-100)
 *                   0 = always off (0% duty)
 *                   50 = half brightness (50% duty)
 *                   100 = always on (100% duty)
 *
 * HOW IT WORKS:
 * The pin is HIGH for (duty_cycle × 10) microseconds, then LOW for the
 * remainder of the 1000 μs period. The eye perceives the average brightness
 * due to persistence of vision.
 */
static void manual_pwm(uint8_t duty_cycle) {
    /* Constrain duty cycle to valid range */
    if (duty_cycle > 100) {
        duty_cycle = 100;
    }

    /* HIGH period: duty_cycle × 10 microseconds */
    PIN_HIGH(D12);
    for (uint8_t i = 0; i < duty_cycle; i++) {
        _delay_us(10);
    }

    /* LOW period: (100 - duty_cycle) × 10 microseconds */
    PIN_LOW(D12);
    for (uint8_t i = 0; i < (100 - duty_cycle); i++) {
        _delay_us(10);
    }
}

/**
 * Main program entry point.
 * @return Never returns (infinite loop).
 */
int main(void) {
    /* Initialize hardware */
    PIN_OUTPUT(D12);                           /* Configure LED pin as output */
    adc_init(ADC_REF_AVCC, ADC_PRESCALER_128); /* Initialize ADC with 5V reference */

    /* Main control loop */
    while (1) {
        /* Read potentiometer position from A0
         * adc_value ranges from 0 (0V) to 1023 (5V)
         */
        uint16_t adc_value = adc_read(A0_ADC);

        /* Convert 10-bit ADC value (0-1023) to duty cycle percentage (0-100)
         * Formula: duty_cycle = (adc_value * 100) / 1023
         * We use 1024 for faster division (bit shift right by 10)
         * Error: ~0.1% (negligible)
         */
        uint8_t duty_cycle = (uint8_t)((adc_value * 100UL) >> 10);

        /* Generate multiple PWM cycles per ADC reading for smooth brightness
         * 20 cycles × 1 ms = 20 ms between ADC readings
         * This gives responsive control while avoiding excessive ADC conversions
         */
        for (uint8_t repeat = 0; repeat < 20; repeat++) {
            manual_pwm(duty_cycle);
        }
    }

    return 0; /* Never reached */
}
