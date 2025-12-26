#define F_CPU 16000000UL
#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>

// Pin Definitions
#define TRIG_PIN PB1
#define ECHO_PIN PB2
#define LED_PIN  PB4

// UART Baud rate calculation
#define BAUD   9600
#define MYUBRR F_CPU / 16 / BAUD - 1

// Function Prototypes
void uart_init(unsigned int ubrr);
int uart_putchar(char data, FILE* stream);
long measure_pulse(void);

// Setup a stream for printf
FILE uart_output = FDEV_SETUP_STREAM(uart_putchar, NULL, _FDEV_SETUP_WRITE);

int main(void) {
    // 1. Initialize UART for Serial.print functionality
    uart_init(MYUBRR);
    stdout = &uart_output;

    // 2. Initialize GPIO
    DDRB |= (1 << TRIG_PIN);   // TRIG as Output
    DDRB &= ~(1 << ECHO_PIN);  // ECHO as Input
    DDRB |= (1 << LED_PIN);    // LED as Output

    // 3. Initialize Timer1 for pulse measurement
    // No prescaler initially, just ensure it's stopped
    TCCR1A = 0;

    while (1) {
        // Send 10us Trigger Pulse
        PORTB &= ~(1 << TRIG_PIN);
        _delay_us(2);
        PORTB |= (1 << TRIG_PIN);
        _delay_us(10);
        PORTB &= ~(1 << TRIG_PIN);

        // Measure duration in microseconds
        long duration = measure_pulse();

        // Convert to distance
        // Speed of sound is 340m/s = 29 microseconds per cm
        // Distance = (duration / 29) / 2
        float distanceCM = (float)duration / 58.0;
        float distanceIN = (float)duration / 148.0;

        // Print results (using standard printf)
        printf("Distance: %.2f cm  %.2f in\n", (double)distanceCM, (double)distanceIN);

        // Logic for LED (Threshold 5cm)
        if (distanceCM > 0 && distanceCM <= 5.0) {
            PORTB |= (1 << LED_PIN);
        } else {
            PORTB &= ~(1 << LED_PIN);
        }

        _delay_ms(100);
    }
}

/**
 * Custom pulseIn replacement using 16-bit Timer1
 * Returns duration in microseconds.
 */
long measure_pulse(void) {
    // 1. Wait for ECHO to go HIGH
    // (With a simple timeout to prevent freezing if sensor is unplugged)
    uint32_t timeout = 1000000;
    while (!(PINB & (1 << ECHO_PIN))) {
        if (timeout-- == 0) return 0;
    }

    // 2. Start Timer1 with Prescaler 8
    // 16MHz / 8 = 2,000,000 ticks per second (1 tick = 0.5us)
    TCNT1 = 0;
    TCCR1B |= (1 << CS11);

    // 3. Wait for ECHO to go LOW
    while (PINB & (1 << ECHO_PIN)) {
        if (TCNT1 > 60000) break;  // Out of range
    }

    // 4. Stop Timer1
    TCCR1B &= ~(1 << CS11);

    // TCNT1 counts 0.5us units, so divide by 2 for microseconds
    return TCNT1 / 2;
}

/**
 * UART Initialization
 */
void uart_init(unsigned int ubrr) {
    UBRR0H = (unsigned char)(ubrr >> 8);
    UBRR0L = (unsigned char)ubrr;
    UCSR0B = (1 << TXEN0);                   // Enable transmitter
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);  // 8-bit data, 1 stop bit
}

/**
 * UART Putchar for printf
 */
int uart_putchar(char data, FILE* stream) {
    if (data == '\n') uart_putchar('\r', stream);
    while (!(UCSR0A & (1 << UDRE0)))
        ;
    UDR0 = data;
    return 0;
}
