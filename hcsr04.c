/**
 * @file hcsr04.c
 * @brief HC-SR04 ultrasonic sensor implementation
 */

#include "hcsr04.h"
#include <avr/io.h>
#include <util/delay.h>

/* HC-SR04 pin definitions - expand based on D9 and D10 */
/* D9 = PB1, D10 = PB2 on ATmega328P */

/* TRIG pin (D9 = PB1) */
#define TRIG_PORT PORTB
#define TRIG_DDR  DDRB
#define TRIG_BIT  PB1

/* ECHO pin (D10 = PB2) */
#define ECHO_PORT PORTB
#define ECHO_DDR  DDRB
#define ECHO_PIN  PINB
#define ECHO_BIT  PB2

void hcsr04_init(void) {
    /* Configure TRIGGER pin as output, initially LOW */
    TRIG_DDR |= (1 << TRIG_BIT);   /* Set as output */
    TRIG_PORT &= ~(1 << TRIG_BIT); /* Set LOW */

    /* Configure ECHO pin as input (no pull-up needed) */
    ECHO_DDR &= ~(1 << ECHO_BIT);  /* Set as input */
    ECHO_PORT &= ~(1 << ECHO_BIT); /* Disable pull-up */

    /* Allow sensor to settle after power-up */
    _delay_ms(50);
}

/**
 * Measures echo pulse width in microseconds using Timer1.
 * More accurate than software delays.
 *
 * @return Pulse width in microseconds, 0 if timeout
 */
static uint32_t hcsr04_measure_pulse_us(void) {
    uint16_t start_time, end_time;
    uint32_t timeout_counter;

    /* Configure Timer1 for microsecond counting
     * Prescaler = 8: 16MHz / 8 = 2MHz = 0.5μs per tick
     * We'll count in 0.5μs and convert to 1μs later
     */
    TCCR1A = 0;           /* Normal mode */
    TCCR1B = (1 << CS11); /* Prescaler = 8 */
    TCNT1  = 0;           /* Reset counter */

    /* Send 10 μs trigger pulse */
    TRIG_PORT |= (1 << TRIG_BIT); /* HIGH */
    _delay_us(10);
    TRIG_PORT &= ~(1 << TRIG_BIT); /* LOW */

    /* Wait for ECHO to go HIGH (start of echo pulse) */
    timeout_counter = 0;
    while ((ECHO_PIN & (1 << ECHO_BIT)) == 0) {
        if (timeout_counter++ > 60000) { /* ~30ms timeout */
            TCCR1B = 0;                  /* Stop timer */
            return 0;
        }
    }

    /* Record start time */
    start_time = TCNT1;

    /* Wait for ECHO to go LOW (end of echo pulse) */
    timeout_counter = 0;
    while ((ECHO_PIN & (1 << ECHO_BIT)) != 0) {
        if (timeout_counter++ > 60000) { /* ~30ms timeout */
            TCCR1B = 0;                  /* Stop timer */
            return 0;
        }
    }

    /* Record end time */
    end_time = TCNT1;

    /* Stop timer */
    TCCR1B = 0;

    /* Calculate pulse width
     * Timer counts in 0.5μs increments, so divide by 2 for microseconds
     */
    uint16_t ticks    = end_time - start_time;
    uint32_t pulse_us = ticks / 2;

    return pulse_us;
}

uint16_t hcsr04_read_cm(void) {
    uint32_t pulse_us = hcsr04_measure_pulse_us();

    if (pulse_us == 0) {
        return 0; /* Measurement failed */
    }

    /* Convert pulse width to distance in centimeters
     * Formula: distance_cm = (pulse_us × 0.0343) / 2
     * Simplified for integer math: distance_cm = pulse_us / 58
     *
     * Derivation:
     * - Speed of sound = 343 m/s = 0.0343 cm/μs
     * - Distance = (pulse_us × 0.0343) / 2
     * - Distance = pulse_us / 58.24 ≈ pulse_us / 58
     */
    uint16_t distance_cm = (uint16_t)(pulse_us / 58);

    /* Validate range (2-400 cm) */
    if (distance_cm < 2 || distance_cm > 400) {
        return 0; /* Out of valid range */
    }

    return distance_cm;
}

uint16_t hcsr04_read_mm(void) {
    uint32_t pulse_us = hcsr04_measure_pulse_us();

    if (pulse_us == 0) {
        return 0;
    }

    /* Convert to millimeters for higher precision
     * Formula: distance_mm = (pulse_us × 0.343) / 2
     * Simplified: distance_mm = pulse_us / 5.82 ≈ (pulse_us * 10) / 58
     */
    uint16_t distance_mm = (uint16_t)((pulse_us * 10UL) / 58);

    /* Validate range (20-4000 mm) */
    if (distance_mm < 20 || distance_mm > 4000) {
        return 0;
    }

    return distance_mm;
}

uint16_t hcsr04_read_inches(void) {
    uint32_t pulse_us = hcsr04_measure_pulse_us();

    if (pulse_us == 0) {
        return 0;
    }

    /* Convert to inches
     * Formula: distance_in = (pulse_us × 0.0135) / 2
     * Simplified: distance_in = pulse_us / 148
     *
     * Derivation:
     * - Speed of sound = 13503 inches/s = 0.0135 inch/μs
     * - Distance = (pulse_us × 0.0135) / 2
     * - Distance = pulse_us / 148.15 ≈ pulse_us / 148
     */
    uint16_t distance_in = (uint16_t)(pulse_us / 148);

    /* Validate range (1-157 inches ≈ 2-400 cm) */
    if (distance_in < 1 || distance_in > 157) {
        return 0;
    }

    return distance_in;
}
