/**
 * @file adc.c
 * @brief ADC library implementation for ATmega328P
 */

#include "adc.h"
#include <avr/io.h>  // for ADMUX, ADCSRA, ADCL, ADCH

void adc_init(uint8_t reference, uint8_t prescaler) {
    /* Configure ADC reference voltage in ADMUX register
     * REFS1:REFS0 bits control reference selection:
     * 00 = AREF pin (external)
     * 01 = AVCC with external capacitor on AREF
     * 11 = Internal 1.1V reference
     */
    ADMUX = 0; /* Clear ADMUX register */

    if (reference == ADC_REF_AVCC) {
        ADMUX |= (1 << REFS0); /* AVCC reference */
    } else if (reference == ADC_REF_INTERNAL) {
        ADMUX |= (1 << REFS1) | (1 << REFS0); /* Internal 1.1V */
    }
    /* For EXTERNAL, leave REFS bits at 00 (already cleared) */

    /* Configure ADC control and status register A (ADCSRA)
     * ADEN = 1: Enable ADC
     * ADPS2:ADPS0: Prescaler selection bits
     */
    ADCSRA = (1 << ADEN) | (prescaler & 0x07);
}

uint16_t adc_read(uint8_t channel) {
    /* Ensure channel is valid (0-5 for A0-A5, or up to 7 for extended channels) */
    channel &= 0x07;

    /* Select ADC channel in ADMUX register
     * Keep reference voltage bits (REFS1:REFS0) unchanged
     * MUX3:MUX0 bits select the channel
     */
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);

    /* Start ADC conversion by setting ADSC bit in ADCSRA */
    ADCSRA |= (1 << ADSC);

    /* Wait for conversion to complete
     * ADSC bit is cleared by hardware when conversion finishes
     * Typical conversion time: 13 ADC clock cycles (~104 μs at 125 kHz)
     */
    while (ADCSRA & (1 << ADSC)) {
        /* Busy-wait until conversion completes */
    }

    /* Read the 10-bit result from ADCL and ADCH registers
     * Must read ADCL first, then ADCH (order matters!)
     * The AVR locks the registers when ADCL is read to ensure consistency
     */
    uint16_t result = ADCL;          /* Read low byte first */
    result |= ((uint16_t)ADCH << 8); /* Combine with high byte */

    return result;
}

uint16_t adc_read_millivolts(uint8_t channel, uint16_t vref_mv) {
    uint16_t adc_value = adc_read(channel);

    /* Convert ADC value to millivolts using integer arithmetic
     * Formula: voltage_mv = (adc_value * vref_mv) / 1023
     * We use 1024 instead of 1023 for faster integer division (bit shift)
     * Error: ~0.1% (negligible for most applications)
     */
    uint32_t voltage_mv = ((uint32_t)adc_value * vref_mv) >> 10; /* Divide by 1024 */

    return (uint16_t)voltage_mv;
}
