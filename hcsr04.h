/**
 * @file hcsr04.h
 * @brief HC-SR04 ultrasonic distance sensor library for ATmega328P
 *
 * SENSOR SPECIFICATIONS:
 * - Measurement range: 2 cm to 400 cm (reliable up to ~300 cm)
 * - Accuracy: ±3 mm
 * - Measuring angle: 15 degrees
 * - Trigger pulse: 10 μs minimum
 * - Echo pulse width: 150 μs to 25 ms (proportional to distance)
 *
 * OPERATING PRINCIPLE:
 * 1. Send 10 μs HIGH pulse to TRIGGER pin
 * 2. Sensor emits 8 ultrasonic pulses at 40 kHz
 * 3. ECHO pin goes HIGH when pulses are sent
 * 4. ECHO pin goes LOW when echo is received
 * 5. Measure ECHO pulse width to calculate distance
 *
 * DISTANCE CALCULATION:
 * - Speed of sound: ~343 m/s at 20°C
 * - Distance = (pulse_width_μs × 0.0343) / 2
 * - Divide by 2 because sound travels to object and back
 *
 * HARDWARE CONNECTIONS:
 * - VCC → 5V
 * - GND → GND
 * - TRIG → Any digital pin (output)
 * - ECHO → Any digital pin (input)
 */

#ifndef HCSR04_H
#define HCSR04_H

#include <stdint.h>

/** Maximum measurement timeout in microseconds (for ~400 cm max range) */
#define HCSR04_TIMEOUT_US 30000

/**
 * Initializes the HC-SR04 sensor pins.
 * Must be called once before using hcsr04_read_cm() or hcsr04_read_mm().
 *
 * This function configures the TRIGGER pin as output (LOW initially)
 * and the ECHO pin as input (no pull-up needed).
 *
 * IMPORTANT: The trigger and echo pin definitions are set via macros
 * in your main.c file before including this header:
 *
 * #define HCSR04_TRIG D9
 * #define HCSR04_ECHO D10
 * #include "hcsr04.h"
 */
void hcsr04_init(void);

/**
 * Measures distance in centimeters.
 *
 * @return Distance in centimeters (2-400 cm)
 *         0 if no echo received (timeout) or out of range
 *
 * MEASUREMENT TIME:
 * - Minimum: ~120 μs (close object at 2 cm)
 * - Maximum: ~30 ms (distant object at 400 cm or timeout)
 * - Recommended delay between measurements: 60 ms
 *
 * USAGE EXAMPLE:
 *   uint16_t distance = hcsr04_read_cm();
 *   if (distance > 0 && distance < 400) {
 *       // Valid measurement
 *   }
 */
uint16_t hcsr04_read_cm(void);

/**
 * Measures distance in millimeters for higher precision.
 *
 * @return Distance in millimeters (20-4000 mm)
 *         0 if no echo received (timeout) or out of range
 *
 * USAGE EXAMPLE:
 *   uint16_t distance_mm = hcsr04_read_mm();
 *   if (distance_mm >= 20 && distance_mm <= 4000) {
 *       // Valid measurement
 *   }
 */
uint16_t hcsr04_read_mm(void);

/**
 * Measures distance in inches.
 *
 * @return Distance in inches (1-157 inches)
 *         0 if no echo received (timeout) or out of range
 *
 * USAGE EXAMPLE:
 *   uint16_t distance_in = hcsr04_read_inches();
 */
uint16_t hcsr04_read_inches(void);

#endif /* HCSR04_H */
