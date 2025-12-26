/**
 * @file serial.c
 * @brief UART serial communication implementation with circular buffers
 */

#include "serial.h"
#include <avr/interrupt.h>
#include <avr/io.h>
#include <string.h>  // for strlen

/* ============================================================================
 * Circular Buffer Implementation for TX and RX
 * ============================================================================ */

/** Transmit circular buffer */
static volatile uint8_t tx_buffer[SERIAL_TX_BUFFER_SIZE];
static volatile uint8_t tx_head = 0; /* Write index */
static volatile uint8_t tx_tail = 0; /* Read index */

/** Receive circular buffer */
static volatile uint8_t rx_buffer[SERIAL_RX_BUFFER_SIZE];
static volatile uint8_t rx_head = 0; /* Write index (ISR) */
static volatile uint8_t rx_tail = 0; /* Read index (application) */

/* ============================================================================
 * UART Interrupt Service Routines
 * ============================================================================ */

/**
 * USART Data Register Empty interrupt (UDRE).
 * Fires when transmit buffer is ready for new data.
 * Sends bytes from TX circular buffer.
 */
ISR(USART_UDRE_vect) {
    if (tx_head != tx_tail) {
        /* Data available in buffer, send it */
        UDR0    = tx_buffer[tx_tail];
        tx_tail = (tx_tail + 1) & (SERIAL_TX_BUFFER_SIZE - 1);
    } else {
        /* Buffer empty, disable UDRE interrupt */
        UCSR0B &= ~(1 << UDRIE0);
    }
}

/**
 * USART Receive Complete interrupt (RXC).
 * Fires when a byte has been received.
 * Stores received byte in RX circular buffer.
 */
ISR(USART_RX_vect) {
    uint8_t data      = UDR0; /* Read received byte */
    uint8_t next_head = (rx_head + 1) & (SERIAL_RX_BUFFER_SIZE - 1);

    if (next_head != rx_tail) {
        /* Buffer not full, store byte */
        rx_buffer[rx_head] = data;
        rx_head            = next_head;
    }
    /* If buffer full, byte is discarded (overflow) */
}

/* ============================================================================
 * Initialization
 * ============================================================================ */

void serial_init(uint32_t baud) {
    /* Calculate UBRR value for desired baud rate
     * Formula: UBRR = (F_CPU / (16 * baud)) - 1
     * For 16 MHz and 9600 baud: UBRR = (16000000 / (16 * 9600)) - 1 = 103
     */
    uint16_t ubrr = (F_CPU / (16UL * baud)) - 1;

    /* Set baud rate registers (UBRR0H:UBRR0L) */
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;

    /* Enable receiver, transmitter, and RX complete interrupt
     * UCSR0B bits:
     * - RXEN0: Receive Enable
     * - TXEN0: Transmit Enable
     * - RXCIE0: RX Complete Interrupt Enable
     */
    UCSR0B = (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0);

    /* Set frame format: 8 data bits, no parity, 1 stop bit (8N1)
     * UCSR0C bits:
     * - UCSZ01:UCSZ00 = 11: 8-bit data
     * - UPM01:UPM00 = 00: No parity (default)
     * - USBS0 = 0: 1 stop bit (default)
     */
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);

    /* Enable global interrupts */
    sei();
}

/* ============================================================================
 * Writing Functions
 * ============================================================================ */

void serial_write(uint8_t data) {
    uint8_t next_head = (tx_head + 1) & (SERIAL_TX_BUFFER_SIZE - 1);

    /* Wait if buffer is full */
    while (next_head == tx_tail) {
        /* Buffer full, wait for space */
    }

    /* Store byte in buffer */
    tx_buffer[tx_head] = data;
    tx_head            = next_head;

    /* Enable UDRE interrupt to start transmission */
    UCSR0B |= (1 << UDRIE0);
}

void serial_print(const char* str) {
    while (*str) {
        serial_write(*str++);
    }
}

void serial_println(const char* str) {
    serial_print(str);
    serial_write('\r'); /* Carriage return */
    serial_write('\n'); /* Line feed */
}

void serial_print_int(int16_t num) {
    char buffer[7]; /* -32768 = 6 chars + null */
    uint8_t i           = 0;
    uint8_t is_negative = 0;

    if (num < 0) {
        is_negative = 1;
        num         = -num;
    }

    /* Convert to string (reverse order) */
    do {
        buffer[i++] = (unsigned char)('0' + (num % 10));
        num /= 10;
    } while (num > 0);

    if (is_negative) {
        buffer[i++] = '-';
    }

    /* Print in correct order */
    while (i > 0) {
        serial_write(buffer[--i]);
    }
}

void serial_print_uint(uint16_t num) {
    char buffer[6]; /* 65535 = 5 chars + null */
    uint8_t i = 0;

    /* Handle zero specially */
    if (num == 0) {
        serial_write('0');
        return;
    }

    /* Convert to string (reverse order) */
    while (num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }

    /* Print in correct order */
    while (i > 0) {
        serial_write(buffer[--i]);
    }
}

void serial_print_long(int32_t num) {
    char buffer[12]; /* -2147483648 = 11 chars + null */
    uint8_t i           = 0;
    uint8_t is_negative = 0;

    if (num < 0) {
        is_negative = 1;
        num         = -num;
    }

    /* Convert to string (reverse order) */
    do {
        buffer[i++] = (unsigned char)('0' + (num % 10));
        num /= 10;
    } while (num > 0);

    if (is_negative) {
        buffer[i++] = '-';
    }

    /* Print in correct order */
    while (i > 0) {
        serial_write(buffer[--i]);
    }
}

void serial_print_ulong(uint32_t num) {
    char buffer[11]; /* 4294967295 = 10 chars + null */
    uint8_t i = 0;

    if (num == 0) {
        serial_write('0');
        return;
    }

    while (num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }

    while (i > 0) {
        serial_write(buffer[--i]);
    }
}

void serial_print_hex(uint8_t num) {
    const char hex_chars[] = "0123456789ABCDEF";
    serial_write(hex_chars[(num >> 4) & 0x0F]); /* High nibble */
    serial_write(hex_chars[num & 0x0F]);        /* Low nibble */
}

void serial_print_hex16(uint16_t num) {
    serial_print_hex((uint8_t)(num >> 8));   /* High byte */
    serial_print_hex((uint8_t)(num & 0xFF)); /* Low byte */
}

void serial_print_bin(uint8_t num) {
    for (int8_t i = 7; i >= 0; i--) {
        serial_write((num & (1 << i)) ? '1' : '0');
    }
}

/* ============================================================================
 * Reading Functions
 * ============================================================================ */

uint8_t serial_available(void) {
    return (rx_head - rx_tail) & (SERIAL_RX_BUFFER_SIZE - 1);
}

uint8_t serial_read(void) {
    if (rx_head == rx_tail) {
        return 0; /* No data available */
    }

    uint8_t data = rx_buffer[rx_tail];
    rx_tail      = (rx_tail + 1) & (SERIAL_RX_BUFFER_SIZE - 1);
    return data;
}

uint8_t serial_read_line(char* buffer, uint8_t max_len) {
    uint8_t count = 0;
    uint8_t data;

    /* Check if there's a newline in the buffer */
    uint8_t temp_tail   = rx_tail;
    uint8_t has_newline = 0;

    while (temp_tail != rx_head) {
        if (rx_buffer[temp_tail] == '\n' || rx_buffer[temp_tail] == '\r') {
            has_newline = 1;
            break;
        }
        temp_tail = (temp_tail + 1) & (SERIAL_RX_BUFFER_SIZE - 1);
    }

    if (!has_newline) {
        return 0; /* No complete line available yet */
    }

    /* Read until newline or buffer full */
    while (count < (max_len - 1) && rx_tail != rx_head) {
        data = serial_read();

        if (data == '\n' || data == '\r') {
            /* Skip additional CR/LF characters */
            while (serial_available() && (serial_peek() == '\n' || serial_peek() == '\r')) {
                serial_read();
            }
            break;
        }

        buffer[count++] = data;
    }

    buffer[count] = '\0'; /* Null terminate */
    return count;
}

uint8_t serial_peek(void) {
    if (rx_head == rx_tail) {
        return 0; /* No data available */
    }

    return rx_buffer[rx_tail];
}

/* ============================================================================
 * Utility Functions
 * ============================================================================ */

void serial_flush(void) {
    /* Wait until TX buffer is empty */
    while (tx_head != tx_tail) {
        /* Wait for transmission to complete */
    }

    /* Wait for last byte to be transmitted from hardware buffer */
    while (!(UCSR0A & (1 << UDRE0))) {
        /* Wait for data register empty */
    }
}

void serial_clear_rx(void) {
    /* Disable interrupts temporarily */
    uint8_t sreg = SREG;
    cli();

    /* Reset RX buffer pointers */
    rx_head = 0;
    rx_tail = 0;

    /* Restore interrupt state */
    SREG = sreg;
}

/* ============================================================================
 * Formatted Output Helpers
 * ============================================================================ */

void serial_print_value(const char* label, int16_t value) {
    serial_print(label);
    serial_print(": ");
    serial_print_int(value);
    serial_println("");
}

void serial_print_uvalue(const char* label, uint16_t value) {
    serial_print(label);
    serial_print(": ");
    serial_print_uint(value);
    serial_println("");
}
