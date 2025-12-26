/**
 * @file serial.h
 * @brief UART serial communication library for ATmega328P (Arduino Uno/Nano)
 *
 * Provides Arduino-like serial communication functions for sending and receiving
 * data via UART (Universal Asynchronous Receiver/Transmitter). Compatible with
 * Arduino IDE Serial Monitor and other serial terminals.
 *
 * UART SPECIFICATIONS (ATmega328P):
 * - Hardware: USART0 peripheral
 * - Pins: D0 (RX/PD0), D1 (TX/PD1)
 * - Baud rates: 300 to 2,000,000 bps (common: 9600, 115200)
 * - Data format: 8 data bits, no parity, 1 stop bit (8N1)
 * - Full duplex: Simultaneous send and receive
 * - TX/RX buffers: Software buffers for non-blocking operation
 *
 * ARDUINO IDE SERIAL MONITOR COMPATIBILITY:
 * - Set matching baud rate in Serial Monitor
 * - Line ending: "Newline" or "Both NL & CR"
 * - This library is fully compatible with Arduino Serial Monitor
 *
 * COMMON BAUD RATES:
 * - 9600: Standard, reliable, good for debugging
 * - 19200: 2× faster than 9600
 * - 38400: 4× faster than 9600
 * - 57600: Common for Bluetooth modules
 * - 115200: Fast, good for high-throughput data
 * - 250000: Used by some 3D printer firmware
 */

#ifndef SERIAL_H
#define SERIAL_H

#include <avr/io.h>
#include <stdint.h>

/* ============================================================================
 * Configuration Constants
 * ============================================================================ */

/** Default baud rate (can be overridden before including serial.h) */
#ifndef SERIAL_BAUD
#define SERIAL_BAUD 9600
#endif

/** TX buffer size (must be power of 2 for efficient circular buffer) */
#define SERIAL_TX_BUFFER_SIZE 64

/** RX buffer size (must be power of 2 for efficient circular buffer) */
#define SERIAL_RX_BUFFER_SIZE 64

/* ============================================================================
 * Initialization
 * ============================================================================ */

/**
 * Initializes UART with specified baud rate.
 * Must be called once before using any other serial functions.
 * Equivalent to Arduino's Serial.begin(baud).
 *
 * @param baud Baud rate in bits per second
 *             Common values: 9600, 19200, 38400, 57600, 115200
 *
 * CONFIGURATION:
 * - Data bits: 8
 * - Parity: None
 * - Stop bits: 1
 * - Format: 8N1 (standard)
 *
 * USAGE EXAMPLE:
 *   serial_init(9600);  // Initialize at 9600 baud
 *   serial_println("Hello, World!");
 */
void serial_init(uint32_t baud);

/* ============================================================================
 * Writing Functions - Send Data
 * ============================================================================ */

/**
 * Writes a single byte to serial.
 * Equivalent to Arduino's Serial.write(byte).
 *
 * @param data Byte to transmit (0-255)
 *
 * USAGE EXAMPLE:
 *   serial_write('A');  // Send ASCII character 'A'
 *   serial_write(65);   // Same as above (65 = 'A')
 *   serial_write(0xFF); // Send binary data
 */
void serial_write(uint8_t data);

/**
 * Writes a null-terminated string to serial.
 * Equivalent to Arduino's Serial.print(string).
 *
 * @param str Null-terminated string to transmit
 *
 * USAGE EXAMPLE:
 *   serial_print("Temperature: ");
 *   serial_print("Hello");
 */
void serial_print(const char* str);

/**
 * Writes a string followed by newline (\r\n).
 * Equivalent to Arduino's Serial.println(string).
 *
 * @param str Null-terminated string to transmit
 *
 * USAGE EXAMPLE:
 *   serial_println("Hello, World!");
 *   serial_println("Sensor initialized");
 */
void serial_println(const char* str);

/**
 * Writes a signed integer as decimal string.
 * Equivalent to Arduino's Serial.print(number).
 *
 * @param num Integer to transmit (-32768 to 32767)
 *
 * USAGE EXAMPLE:
 *   serial_print_int(42);
 *   serial_print_int(-123);
 */
void serial_print_int(int16_t num);

/**
 * Writes an unsigned integer as decimal string.
 * Equivalent to Arduino's Serial.print(number).
 *
 * @param num Unsigned integer to transmit (0 to 65535)
 *
 * USAGE EXAMPLE:
 *   serial_print_uint(1023);
 *   serial_print_uint(65535);
 */
void serial_print_uint(uint16_t num);

/**
 * Writes a long integer as decimal string.
 * Equivalent to Arduino's Serial.print(long_number).
 *
 * @param num Long integer to transmit (-2147483648 to 2147483647)
 *
 * USAGE EXAMPLE:
 *   serial_print_long(123456789L);
 */
void serial_print_long(int32_t num);

/**
 * Writes an unsigned long integer as decimal string.
 *
 * @param num Unsigned long integer (0 to 4294967295)
 *
 * USAGE EXAMPLE:
 *   serial_print_ulong(4000000000UL);
 */
void serial_print_ulong(uint32_t num);

/**
 * Writes a byte as hexadecimal string (2 digits, uppercase).
 * Equivalent to Arduino's Serial.print(byte, HEX).
 *
 * @param num Byte to transmit in hex format (0x00 to 0xFF)
 *
 * USAGE EXAMPLE:
 *   serial_print_hex(0xAB);  // Prints "AB"
 *   serial_print_hex(255);   // Prints "FF"
 */
void serial_print_hex(uint8_t num);

/**
 * Writes a 16-bit value as hexadecimal string (4 digits).
 *
 * @param num 16-bit value to transmit in hex format
 *
 * USAGE EXAMPLE:
 *   serial_print_hex16(0x1234);  // Prints "1234"
 */
void serial_print_hex16(uint16_t num);

/**
 * Writes a byte as binary string (8 bits).
 * Equivalent to Arduino's Serial.print(byte, BIN).
 *
 * @param num Byte to transmit in binary format
 *
 * USAGE EXAMPLE:
 *   serial_print_bin(0b10101010);  // Prints "10101010"
 *   serial_print_bin(170);         // Same as above
 */
void serial_print_bin(uint8_t num);

/* ============================================================================
 * Reading Functions - Receive Data
 * ============================================================================ */

/**
 * Checks if data is available in receive buffer.
 * Equivalent to Arduino's Serial.available().
 *
 * @return Number of bytes available to read (0 if none)
 *
 * USAGE EXAMPLE:
 *   if (serial_available()) {
 *       uint8_t data = serial_read();
 *   }
 */
uint8_t serial_available(void);

/**
 * Reads one byte from receive buffer.
 * Equivalent to Arduino's Serial.read().
 *
 * @return Received byte (0-255), or 0 if no data available
 *
 * NOTE: Check serial_available() first to distinguish between
 * receiving 0x00 and having no data available.
 *
 * USAGE EXAMPLE:
 *   if (serial_available()) {
 *       uint8_t byte = serial_read();
 *       serial_print("Received: ");
 *       serial_print_hex(byte);
 *       serial_println("");
 *   }
 */
uint8_t serial_read(void);

/**
 * Reads a line of text from serial into buffer until newline or buffer full.
 * Equivalent to Arduino's Serial.readStringUntil('\n').
 *
 * @param buffer Buffer to store received string
 * @param max_len Maximum buffer size (including null terminator)
 * @return Number of characters read (excluding null terminator)
 *         0 if no complete line available yet
 *
 * BEHAVIOR:
 * - Reads until '\n', '\r', or buffer full
 * - Removes trailing '\r' and '\n'
 * - Null-terminates the string
 * - Non-blocking: returns 0 if line not complete
 *
 * USAGE EXAMPLE:
 *   char buffer[32];
 *   uint8_t len = serial_read_line(buffer, sizeof(buffer));
 *   if (len > 0) {
 *       serial_print("You sent: ");
 *       serial_println(buffer);
 *   }
 */
uint8_t serial_read_line(char* buffer, uint8_t max_len);

/**
 * Peeks at the next byte without removing it from buffer.
 * Equivalent to Arduino's Serial.peek().
 *
 * @return Next byte in buffer, or 0 if no data available
 *
 * USAGE EXAMPLE:
 *   if (serial_available()) {
 *       uint8_t next = serial_peek();
 *       if (next == 'A') {
 *           serial_read();  // Consume the byte
 *       }
 *   }
 */
uint8_t serial_peek(void);

/* ============================================================================
 * Utility Functions
 * ============================================================================ */

/**
 * Waits until all outgoing data has been transmitted.
 * Equivalent to Arduino's Serial.flush().
 *
 * USAGE EXAMPLE:
 *   serial_println("Critical message");
 *   serial_flush();  // Ensure it's sent before proceeding
 */
void serial_flush(void);

/**
 * Clears the receive buffer, discarding all pending data.
 * No direct Arduino equivalent.
 *
 * USAGE EXAMPLE:
 *   serial_clear_rx();  // Discard old data before reading new
 */
void serial_clear_rx(void);

/* ============================================================================
 * Formatted Output Helpers
 * ============================================================================ */

/**
 * Prints a labeled integer value with newline.
 * Convenience function for debugging.
 *
 * @param label Description string
 * @param value Integer value to print
 *
 * USAGE EXAMPLE:
 *   serial_print_value("Distance", distance_cm);
 *   // Prints: "Distance: 42"
 */
void serial_print_value(const char* label, int16_t value);

/**
 * Prints a labeled unsigned integer value with newline.
 *
 * @param label Description string
 * @param value Unsigned integer value
 *
 * USAGE EXAMPLE:
 *   serial_print_uvalue("ADC Reading", adc_read(A0_ADC));
 *   // Prints: "ADC Reading: 1023"
 */
void serial_print_uvalue(const char* label, uint16_t value);

#endif /* SERIAL_H */
