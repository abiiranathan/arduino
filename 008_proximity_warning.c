/**
 * @file main.c
 * @brief Proximity Warning System with HC-SR04, LED, and Potentiometer
 *
 * HARDWARE SETUP:
 *
 * HC-SR04 Ultrasonic Sensor:
 *   VCC  → 5V
 *   GND  → GND
 *   TRIG → D9 (trigger pin)
 *   ECHO → D10 (echo pin)
 *
 * LED:
 *   Anode (+) → D13 (built-in LED, or external LED with 220Ω resistor)
 *   Cathode (-) → GND
 *
 * Potentiometer (10kΩ):
 *   Left pin   → GND
 *   Middle pin → A0 (wiper)
 *   Right pin  → 5V
 *
 * OPERATION:
 * This is a proximity warning system where:
 * - HC-SR04 measures distance to nearest object
 * - Potentiometer sets the warning threshold distance (0-100 cm adjustable)
 * - LED blinks faster as object gets closer to threshold
 * - LED is solid ON when object is closer than threshold
 * - LED is OFF when object is farther than threshold
 *
 * PRACTICAL USES:
 * - Parking sensor (car backup warning)
 * - Object detection alarm
 * - Adjustable proximity sensor for robotics
 * - Distance-based automation trigger
 */

#include <util/delay.h>
#include "adc.h"
#include "pins.h"

/* Define HC-SR04 pins before including the library */
#define HCSR04_TRIG D9
#define HCSR04_ECHO D10
#include "hcsr04.h"

/** Minimum threshold distance in centimeters (safety limit) */
#define MIN_THRESHOLD_CM 5

/** Maximum threshold distance in centimeters (potentiometer full scale) */
#define MAX_THRESHOLD_CM 100

/** Blink frequency zones for distance warning */
#define ZONE_CRITICAL   0 /* Object at or below threshold: solid ON */
#define ZONE_VERY_CLOSE 1 /* Very close: fast blink (100 ms) */
#define ZONE_CLOSE      2 /* Close: medium blink (300 ms) */
#define ZONE_NEAR       3 /* Near: slow blink (600 ms) */
#define ZONE_FAR        4 /* Far: LED OFF */

/**
 * Determines warning zone based on distance relative to threshold.
 *
 * @param distance_cm Current measured distance in centimeters
 * @param threshold_cm Warning threshold set by potentiometer
 * @return Zone number (0-4) indicating proximity level
 */
static uint8_t get_warning_zone(uint16_t distance_cm, uint16_t threshold_cm) {
    if (distance_cm == 0) {
        return ZONE_FAR; /* Invalid reading, treat as far */
    }

    if (distance_cm <= threshold_cm) {
        return ZONE_CRITICAL; /* At or below threshold */
    }

    /* Calculate percentage above threshold */
    uint16_t margin = distance_cm - threshold_cm;

    if (margin <= 10) {
        return ZONE_VERY_CLOSE; /* Within 10 cm of threshold */
    } else if (margin <= 25) {
        return ZONE_CLOSE; /* Within 25 cm of threshold */
    } else if (margin <= 50) {
        return ZONE_NEAR; /* Within 50 cm of threshold */
    } else {
        return ZONE_FAR; /* More than 50 cm above threshold */
    }
}

/**
 * Controls LED blinking pattern based on warning zone.
 *
 * @param zone Warning zone number (0-4)
 */
static void handle_led_pattern(uint8_t zone) {
    switch (zone) {
        case ZONE_CRITICAL:
            /* Solid ON - critical proximity */
            PIN_HIGH(LED_BUILTIN);
            _delay_ms(100);
            break;

        case ZONE_VERY_CLOSE:
            /* Fast blink - very close to threshold */
            PIN_TOGGLE(LED_BUILTIN);
            _delay_ms(100);
            break;

        case ZONE_CLOSE:
            /* Medium blink - getting close */
            PIN_TOGGLE(LED_BUILTIN);
            _delay_ms(300);
            break;

        case ZONE_NEAR:
            /* Slow blink - approaching threshold */
            PIN_TOGGLE(LED_BUILTIN);
            _delay_ms(600);
            break;

        case ZONE_FAR:
        default:
            /* OFF - safe distance */
            PIN_LOW(LED_BUILTIN);
            _delay_ms(100);
            break;
    }
}

/**
 * Main program entry point.
 * @return Never returns (infinite loop).
 */
int main(void) {
    /* Initialize hardware */
    PIN_OUTPUT(LED_BUILTIN);                   /* LED output */
    adc_init(ADC_REF_AVCC, ADC_PRESCALER_128); /* ADC for potentiometer */
    hcsr04_init();                             /* HC-SR04 ultrasonic sensor */

    /* Startup LED flash to indicate system ready */
    for (uint8_t i = 0; i < 3; i++) {
        PIN_HIGH(LED_BUILTIN);
        _delay_ms(100);
        PIN_LOW(LED_BUILTIN);
        _delay_ms(100);
    }

    /* Main control loop */
    while (1) {
        /* Read potentiometer to set threshold distance (5-100 cm)
         * ADC value 0-1023 maps to MIN_THRESHOLD_CM to MAX_THRESHOLD_CM
         */
        uint16_t pot_value = adc_read(A0_ADC);
        uint16_t threshold_cm =
            MIN_THRESHOLD_CM + (uint16_t)(((uint32_t)pot_value * (MAX_THRESHOLD_CM - MIN_THRESHOLD_CM)) >> 10);

        /* Measure distance with HC-SR04 */
        uint16_t distance_cm = hcsr04_read_cm();

        /* Determine warning zone based on distance vs threshold */
        uint8_t zone = get_warning_zone(distance_cm, threshold_cm);

        /* Control LED pattern based on zone */
        handle_led_pattern(zone);

        /* Small delay between measurement cycles
         * HC-SR04 recommends minimum 60 ms between measurements
         * Our LED patterns already provide this delay
         */
    }

    return 0; /* Never reached */
}
