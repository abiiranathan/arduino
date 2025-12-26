/**
 * @file adc.h
 * @brief Simple ADC library for ATmega328P (Arduino Uno/Nano)
 *
 * Provides easy-to-use functions for reading analog voltages from pins A0-A5.
 * Equivalent to Arduino's analogRead() function.
 *
 * ADC SPECIFICATIONS:
 * - Resolution: 10-bit (0-1023)
 * - Input voltage range: 0V to AREF (default 5V)
 * - Conversion time: ~100 microseconds
 * - Channels: 6 (A0-A5 on Uno/Nano)
 */

#ifndef ADC_H
#define ADC_H

#include <avr/io.h>  // for ADC registers
#include <stdint.h>  // for uint16_t, uint8_t

/* ============================================================================
 * ADC Reference Voltage Selection
 * ============================================================================
 *
 * The ADC compares input voltage against a reference voltage to produce
 * a digital value. Three reference options are available:
 *
 * ADC_REF_AVCC (default):
 *   - Uses VCC (5V on Uno/Nano) as reference
 *   - Input range: 0V to 5V → Output: 0 to 1023
 *   - Most common choice for general-purpose sensors
 *
 * ADC_REF_INTERNAL:
 *   - Uses internal 1.1V bandgap reference
 *   - Input range: 0V to 1.1V → Output: 0 to 1023
 *   - Higher resolution for low-voltage signals
 *   - More stable than VCC-based reference
 *
 * ADC_REF_EXTERNAL:
 *   - Uses external voltage applied to AREF pin
 *   - Input range: 0V to AREF voltage → Output: 0 to 1023
 *   - For precision measurements with stable reference
 *   - IMPORTANT: Never apply voltage > VCC to AREF
 */
#define ADC_REF_AVCC     0 /* Default: VCC (5V) reference */
#define ADC_REF_INTERNAL 1 /* Internal 1.1V reference */
#define ADC_REF_EXTERNAL 2 /* External AREF pin reference */

/* ============================================================================
 * ADC Prescaler Selection
 * ============================================================================
 *
 * The ADC requires a clock frequency between 50-200 kHz for maximum accuracy.
 * The prescaler divides the system clock (16 MHz on Uno/Nano) to achieve this.
 *
 * Prescaler values and resulting ADC clock frequencies (F_CPU = 16 MHz):
 * - ADC_PRESCALER_128 → 125 kHz (RECOMMENDED for accuracy)
 * - ADC_PRESCALER_64  → 250 kHz (faster but less accurate)
 * - ADC_PRESCALER_32  → 500 kHz (fast but reduced accuracy)
 *
 * Trade-off: Lower prescaler = faster conversion, higher prescaler = more accurate
 */
#define ADC_PRESCALER_128 7 /* 16MHz / 128 = 125 kHz (default, most accurate) */
#define ADC_PRESCALER_64  6 /* 16MHz / 64  = 250 kHz (faster) */
#define ADC_PRESCALER_32  5 /* 16MHz / 32  = 500 kHz (fastest) */

/**
 * Initializes the ADC with specified reference voltage and prescaler.
 * Call this once at the start of your program before using adc_read().
 *
 * @param reference Reference voltage selection:
 *                  ADC_REF_AVCC (5V, default)
 *                  ADC_REF_INTERNAL (1.1V)
 *                  ADC_REF_EXTERNAL (AREF pin)
 * @param prescaler ADC clock prescaler:
 *                  ADC_PRESCALER_128 (most accurate, default)
 *                  ADC_PRESCALER_64 (faster)
 *                  ADC_PRESCALER_32 (fastest)
 *
 * USAGE EXAMPLE:
 *   adc_init(ADC_REF_AVCC, ADC_PRESCALER_128);  // Default settings
 */
void adc_init(uint8_t reference, uint8_t prescaler);

/**
 * Reads analog voltage from specified ADC channel.
 * Equivalent to Arduino's analogRead(pin).
 *
 * @param channel ADC channel number (0-5 for A0-A5)
 *                Use A0_ADC, A1_ADC, etc. from pins.h
 * @return 10-bit ADC value (0-1023)
 *         0 = 0V (or GND)
 *         1023 = Reference voltage (5V with AVCC reference)
 *
 * USAGE EXAMPLE:
 *   uint16_t value = adc_read(A0_ADC);  // Read from A0
 *   // value ranges from 0 (0V) to 1023 (5V)
 *
 * CONVERSION FORMULA:
 *   Voltage = (adc_value / 1023.0) * Reference_Voltage
 *   Example with AVCC reference (5V):
 *     voltage = (value / 1023.0) * 5.0
 */
uint16_t adc_read(uint8_t channel);

/**
 * Reads analog voltage and converts to actual voltage value.
 * Returns voltage as millivolts (mV) to avoid floating-point operations.
 *
 * @param channel ADC channel number (0-5)
 * @param vref_mv Reference voltage in millivolts:
 *                5000 for AVCC (5V)
 *                1100 for internal reference (1.1V)
 *                Custom value for external AREF
 * @return Voltage in millivolts (0-vref_mv)
 *
 * USAGE EXAMPLE:
 *   uint16_t voltage_mv = adc_read_millivolts(A0_ADC, 5000);
 *   // voltage_mv ranges from 0 to 5000 (0V to 5V)
 */
uint16_t adc_read_millivolts(uint8_t channel, uint16_t vref_mv);

#endif /* ADC_H */
