/**
 * @file pins.h
 * @brief Complete Arduino Uno/Nano (ATmega328P) pin definitions and utilities
 *
 * This header provides a complete abstraction layer for Arduino pins, eliminating
 * the need for the Arduino IDE. All pins are mapped to their AVR register locations
 * with comprehensive documentation of their capabilities and special functions.
 *
 * UNDERSTANDING AVR GPIO REGISTERS:
 * Each pin is controlled by 3 hardware registers in the AVR microcontroller:
 *
 * - DDRx (Data Direction Register): Configures pin as INPUT (0) or OUTPUT (1)
 * - PORTx (Port Output Register):
 *     * For OUTPUT pins: Sets pin HIGH (1) or LOW (0)
 *     * For INPUT pins: Enables (1) or disables (0) internal pull-up resistor
 * - PINx (Port Input Register): Reads the current electrical state of the pin
 *
 * Where 'x' is the port letter (B, C, or D on ATmega328P).
 * Each port has 8 pins, accessed by bit positions 0-7.
 *
 * EXAMPLE - Blinking D13 (Built-in LED):
 *   PIN_OUTPUT(D13);        // Configure as output
 *   PIN_HIGH(D13);          // Turn on
 *   _delay_ms(1000);
 *   PIN_LOW(D13);           // Turn off
 *
 * EXAMPLE - Reading a button on D2 with pull-up:
 *   PIN_INPUT(D2);          // Configure as input
 *   PIN_PULLUP(D2);         // Enable internal pull-up (pin reads HIGH when floating)
 *   if (PIN_READ(D2)) {     // Button not pressed (pull-up keeps it HIGH)
 *       // do something
 *   }
 */

#ifndef PINS_H
#define PINS_H

#include <avr/io.h>  // for AVR port register definitions

/* ============================================================================
 * DIGITAL PINS - DETAILED DOCUMENTATION
 * ============================================================================
 *
 * Arduino Uno/Nano has 14 digital I/O pins (D0-D13). Many have special functions:
 * - PWM: Pulse Width Modulation capable (analogWrite equivalent)
 * - INT: External interrupt capable (attachInterrupt equivalent)
 * - SPI: Serial Peripheral Interface bus pins
 * - UART: Hardware serial communication (Serial.begin equivalent)
 *
 * Each pin definition provides:
 * - Dxx_PORT: The PORT register for writing output values
 * - Dxx_DDR:  The DDR register for setting direction (input/output)
 * - Dxx_PIN:  The PIN register for reading input values
 * - Dxx_BIT:  The bit position (0-7) within the registers
 */

/* ----------------------------------------------------------------------------
 * Digital Pin 0 - UART RX (Receive)
 *
 * SPECIAL FUNCTIONS:
 * - UART RX: Hardware serial receive pin (Serial.read() equivalent)
 * - Connected to USB-to-Serial chip on Arduino board
 *
 * IMPORTANT: Avoid using D0 for general I/O if you need Serial communication.
 * The USB connection uses this pin, and setting it as OUTPUT can interfere
 * with serial uploads and communication.
 *
 * HARDWARE: AVR Port D, Pin 0 (PD0)
 * ---------------------------------------------------------------------------- */
#define D0_PORT PORTD
#define D0_DDR  DDRD
#define D0_PIN  PIND
#define D0_BIT  PD0

/* ----------------------------------------------------------------------------
 * Digital Pin 1 - UART TX (Transmit)
 *
 * SPECIAL FUNCTIONS:
 * - UART TX: Hardware serial transmit pin (Serial.write() equivalent)
 * - Connected to USB-to-Serial chip on Arduino board
 *
 * IMPORTANT: Avoid using D1 for general I/O if you need Serial communication.
 *
 * HARDWARE: AVR Port D, Pin 1 (PD1)
 * ---------------------------------------------------------------------------- */
#define D1_PORT PORTD
#define D1_DDR  DDRD
#define D1_PIN  PIND
#define D1_BIT  PD1

/* ----------------------------------------------------------------------------
 * Digital Pin 2 - External Interrupt 0 (INT0)
 *
 * SPECIAL FUNCTIONS:
 * - INT0: External interrupt 0 (attachInterrupt(0, ...) equivalent)
 * - Can trigger interrupts on RISING, FALLING, CHANGE, or LOW level
 *
 * COMMON USES:
 * - Button inputs requiring immediate response
 * - Rotary encoder inputs
 * - Signal detection from external sensors
 *
 * HARDWARE: AVR Port D, Pin 2 (PD2)
 * ---------------------------------------------------------------------------- */
#define D2_PORT PORTD
#define D2_DDR  DDRD
#define D2_PIN  PIND
#define D2_BIT  PD2

/* ----------------------------------------------------------------------------
 * Digital Pin 3 - PWM, External Interrupt 1 (INT1)
 *
 * SPECIAL FUNCTIONS:
 * - PWM: 8-bit PWM output via Timer2 (analogWrite() equivalent)
 * - INT1: External interrupt 1 (attachInterrupt(1, ...) equivalent)
 *
 * PWM DETAILS:
 * - Frequency: ~490 Hz (Timer2)
 * - Resolution: 8-bit (0-255)
 * - Useful for motor control, LED dimming, audio generation
 *
 * HARDWARE: AVR Port D, Pin 3 (PD3), Timer2 Output Compare B (OC2B)
 * ---------------------------------------------------------------------------- */
#define D3_PORT PORTD
#define D3_DDR  DDRD
#define D3_PIN  PIND
#define D3_BIT  PD3

/* ----------------------------------------------------------------------------
 * Digital Pin 4 - General Purpose I/O
 *
 * SPECIAL FUNCTIONS: None
 *
 * COMMON USES:
 * - General digital I/O
 * - LED control
 * - Button/switch inputs
 * - Sensor digital outputs
 *
 * HARDWARE: AVR Port D, Pin 4 (PD4)
 * ---------------------------------------------------------------------------- */
#define D4_PORT PORTD
#define D4_DDR  DDRD
#define D4_PIN  PIND
#define D4_BIT  PD4

/* ----------------------------------------------------------------------------
 * Digital Pin 5 - PWM
 *
 * SPECIAL FUNCTIONS:
 * - PWM: 8-bit PWM output via Timer0 (analogWrite() equivalent)
 *
 * PWM DETAILS:
 * - Frequency: ~976 Hz (Timer0, shared with millis() timing)
 * - Resolution: 8-bit (0-255)
 *
 * NOTE: Timer0 is used by Arduino's millis() and delay() functions.
 * Using this PWM doesn't interfere with timing, but directly manipulating
 * Timer0 registers will affect millis() accuracy.
 *
 * HARDWARE: AVR Port D, Pin 5 (PD5), Timer0 Output Compare B (OC0B)
 * ---------------------------------------------------------------------------- */
#define D5_PORT PORTD
#define D5_DDR  DDRD
#define D5_PIN  PIND
#define D5_BIT  PD5

/* ----------------------------------------------------------------------------
 * Digital Pin 6 - PWM
 *
 * SPECIAL FUNCTIONS:
 * - PWM: 8-bit PWM output via Timer0 (analogWrite() equivalent)
 *
 * PWM DETAILS:
 * - Frequency: ~976 Hz (Timer0, shared with millis() timing)
 * - Resolution: 8-bit (0-255)
 *
 * HARDWARE: AVR Port D, Pin 6 (PD6), Timer0 Output Compare A (OC0A)
 * ---------------------------------------------------------------------------- */
#define D6_PORT PORTD
#define D6_DDR  DDRD
#define D6_PIN  PIND
#define D6_BIT  PD6

/* ----------------------------------------------------------------------------
 * Digital Pin 7 - General Purpose I/O
 *
 * SPECIAL FUNCTIONS: None
 *
 * HARDWARE: AVR Port D, Pin 7 (PD7)
 * ---------------------------------------------------------------------------- */
#define D7_PORT PORTD
#define D7_DDR  DDRD
#define D7_PIN  PIND
#define D7_BIT  PD7

/* ----------------------------------------------------------------------------
 * Digital Pin 8 - General Purpose I/O
 *
 * SPECIAL FUNCTIONS: None
 *
 * NOTE: This is the first pin on Port B. Port B pins (D8-D13) are often
 * used together for parallel communication or controlling multiple LEDs.
 *
 * HARDWARE: AVR Port B, Pin 0 (PB0)
 * ---------------------------------------------------------------------------- */
#define D8_PORT PORTB
#define D8_DDR  DDRB
#define D8_PIN  PINB
#define D8_BIT  PB0

/* ----------------------------------------------------------------------------
 * Digital Pin 9 - PWM
 *
 * SPECIAL FUNCTIONS:
 * - PWM: 8-bit PWM output via Timer1 (analogWrite() equivalent)
 *
 * PWM DETAILS:
 * - Frequency: ~490 Hz (Timer1, 16-bit timer in 8-bit mode)
 * - Resolution: 8-bit (0-255)
 * - Timer1 can also provide 16-bit PWM with custom configuration
 *
 * HARDWARE: AVR Port B, Pin 1 (PB1), Timer1 Output Compare A (OC1A)
 * ---------------------------------------------------------------------------- */
#define D9_PORT PORTB
#define D9_DDR  DDRB
#define D9_PIN  PINB
#define D9_BIT  PB1

/* ----------------------------------------------------------------------------
 * Digital Pin 10 - PWM, SPI SS (Slave Select)
 *
 * SPECIAL FUNCTIONS:
 * - PWM: 8-bit PWM output via Timer1 (analogWrite() equivalent)
 * - SPI SS: Slave Select for SPI communication (SPI.begin() uses this)
 *
 * SPI DETAILS:
 * - When Arduino is SPI Master: Use as chip select output for slave devices
 * - When Arduino is SPI Slave: Acts as input to enable/disable SPI reception
 * - Must be OUTPUT when in SPI Master mode (even if not used for chip select)
 *
 * HARDWARE: AVR Port B, Pin 2 (PB2), Timer1 Output Compare B (OC1B)
 * ---------------------------------------------------------------------------- */
#define D10_PORT PORTB
#define D10_DDR  DDRB
#define D10_PIN  PINB
#define D10_BIT  PB2

/* ----------------------------------------------------------------------------
 * Digital Pin 11 - PWM, SPI MOSI (Master Out Slave In)
 *
 * SPECIAL FUNCTIONS:
 * - PWM: 8-bit PWM output via Timer2 (analogWrite() equivalent)
 * - SPI MOSI: Master data output / Slave data input (SPI.transfer() equivalent)
 *
 * SPI DETAILS:
 * - When Arduino is SPI Master: OUTPUT - sends data to slave devices
 * - When Arduino is SPI Slave: INPUT - receives data from master device
 * - Used by: SD cards, TFT displays, sensors with SPI interface
 *
 * HARDWARE: AVR Port B, Pin 3 (PB3), Timer2 Output Compare A (OC2A)
 * ---------------------------------------------------------------------------- */
#define D11_PORT PORTB
#define D11_DDR  DDRB
#define D11_PIN  PINB
#define D11_BIT  PB3

/* ----------------------------------------------------------------------------
 * Digital Pin 12 - SPI MISO (Master In Slave Out)
 *
 * SPECIAL FUNCTIONS:
 * - SPI MISO: Master data input / Slave data output (SPI.transfer() equivalent)
 *
 * SPI DETAILS:
 * - When Arduino is SPI Master: INPUT - receives data from slave devices
 * - When Arduino is SPI Slave: OUTPUT - sends data to master device
 *
 * HARDWARE: AVR Port B, Pin 4 (PB4)
 * ---------------------------------------------------------------------------- */
#define D12_PORT PORTB
#define D12_DDR  DDRB
#define D12_PIN  PINB
#define D12_BIT  PB4

/* ----------------------------------------------------------------------------
 * Digital Pin 13 - SPI SCK (Serial Clock), Built-in LED
 *
 * SPECIAL FUNCTIONS:
 * - SPI SCK: Clock signal for SPI communication (SPI.begin() uses this)
 * - Built-in LED: Most Arduino boards have an LED connected to this pin
 *
 * SPI DETAILS:
 * - When Arduino is SPI Master: OUTPUT - generates clock for slave devices
 * - When Arduino is SPI Slave: INPUT - receives clock from master device
 * - Clock speed configurable (default ~4 MHz, up to 8 MHz)
 *
 * LED NOTE:
 * - The onboard LED is useful for debugging without extra hardware
 * - Some boards have a current-limiting resistor, allowing direct drive
 * - LED adds ~1-2mA load when HIGH
 *
 * HARDWARE: AVR Port B, Pin 5 (PB5)
 * ---------------------------------------------------------------------------- */
#define D13_PORT PORTB
#define D13_DDR  DDRB
#define D13_PIN  PINB
#define D13_BIT  PB5

/* ============================================================================
 * ANALOG PINS - DETAILED DOCUMENTATION
 * ============================================================================
 *
 * Arduino Uno/Nano has 6 analog input pins (A0-A5) that can also be used as
 * digital I/O pins (D14-D19). These pins can:
 *
 * ANALOG INPUT (ADC - Analog to Digital Converter):
 * - Read analog voltages from 0V to 5V (or AREF voltage)
 * - 10-bit resolution: 0-1023 (analogRead() equivalent)
 * - Conversion time: ~100 microseconds per reading
 * - Reference voltage configurable: DEFAULT (5V), INTERNAL (1.1V), EXTERNAL
 *
 * DIGITAL I/O:
 * - Can be used exactly like digital pins D0-D13
 * - No PWM capability on analog pins
 *
 * Each analog pin definition provides:
 * - Axx_PORT: The PORT register for digital output
 * - Axx_DDR:  The DDR register for setting direction
 * - Axx_PIN:  The PIN register for digital input
 * - Axx_BIT:  The bit position within the registers
 * - Axx_ADC:  The ADC channel number (0-5) for analog reads
 */

/* ----------------------------------------------------------------------------
 * Analog Pin 0 (Digital Pin 14) - ADC Channel 0
 *
 * SPECIAL FUNCTIONS:
 * - ADC0: 10-bit analog input (analogRead(A0) equivalent)
 * - Digital I/O: Can be used as D14 for digital read/write
 *
 * COMMON USES:
 * - Potentiometer inputs
 * - Analog sensors (temperature, light, distance)
 * - Battery voltage monitoring
 *
 * HARDWARE: AVR Port C, Pin 0 (PC0), ADC Channel 0
 * ---------------------------------------------------------------------------- */
#define A0_PORT PORTC
#define A0_DDR  DDRC
#define A0_PIN  PINC
#define A0_BIT  PC0
#define A0_ADC  0 /* ADC multiplexer channel number */

/* ----------------------------------------------------------------------------
 * Analog Pin 1 (Digital Pin 15) - ADC Channel 1
 *
 * SPECIAL FUNCTIONS:
 * - ADC1: 10-bit analog input (analogRead(A1) equivalent)
 * - Digital I/O: Can be used as D15 for digital read/write
 *
 * HARDWARE: AVR Port C, Pin 1 (PC1), ADC Channel 1
 * ---------------------------------------------------------------------------- */
#define A1_PORT PORTC
#define A1_DDR  DDRC
#define A1_PIN  PINC
#define A1_BIT  PC1
#define A1_ADC  1

/* ----------------------------------------------------------------------------
 * Analog Pin 2 (Digital Pin 16) - ADC Channel 2
 *
 * SPECIAL FUNCTIONS:
 * - ADC2: 10-bit analog input (analogRead(A2) equivalent)
 * - Digital I/O: Can be used as D16 for digital read/write
 *
 * HARDWARE: AVR Port C, Pin 2 (PC2), ADC Channel 2
 * ---------------------------------------------------------------------------- */
#define A2_PORT PORTC
#define A2_DDR  DDRC
#define A2_PIN  PINC
#define A2_BIT  PC2
#define A2_ADC  2

/* ----------------------------------------------------------------------------
 * Analog Pin 3 (Digital Pin 17) - ADC Channel 3
 *
 * SPECIAL FUNCTIONS:
 * - ADC3: 10-bit analog input (analogRead(A3) equivalent)
 * - Digital I/O: Can be used as D17 for digital read/write
 *
 * HARDWARE: AVR Port C, Pin 3 (PC3), ADC Channel 3
 * ---------------------------------------------------------------------------- */
#define A3_PORT PORTC
#define A3_DDR  DDRC
#define A3_PIN  PINC
#define A3_BIT  PC3
#define A3_ADC  3

/* ----------------------------------------------------------------------------
 * Analog Pin 4 (Digital Pin 18) - ADC Channel 4, I2C SDA (Data)
 *
 * SPECIAL FUNCTIONS:
 * - ADC4: 10-bit analog input (analogRead(A4) equivalent)
 * - I2C SDA: Two-Wire Interface data line (Wire.begin() uses this)
 * - Digital I/O: Can be used as D18 for digital read/write
 *
 * I2C DETAILS:
 * - SDA: Bidirectional data line for I2C/TWI communication
 * - Used by: OLED displays, RTC modules, many sensors (BMP280, MPU6050, etc.)
 * - Requires external pull-up resistors (typically 4.7kΩ to 5V)
 * - Speed: Standard (100 kHz) or Fast (400 kHz) mode
 *
 * IMPORTANT: When using I2C, don't use A4/A5 for analog reads or digital I/O
 *
 * HARDWARE: AVR Port C, Pin 4 (PC4), ADC Channel 4, TWI SDA
 * ---------------------------------------------------------------------------- */
#define A4_PORT PORTC
#define A4_DDR  DDRC
#define A4_PIN  PINC
#define A4_BIT  PC4
#define A4_ADC  4

/* ----------------------------------------------------------------------------
 * Analog Pin 5 (Digital Pin 19) - ADC Channel 5, I2C SCL (Clock)
 *
 * SPECIAL FUNCTIONS:
 * - ADC5: 10-bit analog input (analogRead(A5) equivalent)
 * - I2C SCL: Two-Wire Interface clock line (Wire.begin() uses this)
 * - Digital I/O: Can be used as D19 for digital read/write
 *
 * I2C DETAILS:
 * - SCL: Clock line for I2C/TWI communication, generated by master device
 * - Requires external pull-up resistors (typically 4.7kΩ to 5V)
 *
 * IMPORTANT: When using I2C, don't use A4/A5 for analog reads or digital I/O
 *
 * HARDWARE: AVR Port C, Pin 5 (PC5), ADC Channel 5, TWI SCL
 * ---------------------------------------------------------------------------- */
#define A5_PORT PORTC
#define A5_DDR  DDRC
#define A5_PIN  PINC
#define A5_BIT  PC5
#define A5_ADC  5

/* ============================================================================
 * SPECIAL FUNCTION ALIASES
 * ============================================================================
 *
 * These aliases provide descriptive names for pins based on their special
 * hardware functions. Use these when your code is specifically utilizing
 * the special function (e.g., use SPI_MOSI_* when doing SPI communication).
 */

/* ----------------------------------------------------------------------------
 * Built-in LED
 *
 * DESCRIPTION:
 * Most Arduino boards have an LED connected to D13 (PB5). This LED is useful
 * for debugging and testing without requiring external components.
 *
 * USAGE EXAMPLE:
 *   PIN_OUTPUT(LED_BUILTIN);
 *   PIN_HIGH(LED_BUILTIN);  // Turn on built-in LED
 * ---------------------------------------------------------------------------- */
#define LED_BUILTIN_PORT D13_PORT
#define LED_BUILTIN_DDR  D13_DDR
#define LED_BUILTIN_PIN  D13_PIN
#define LED_BUILTIN_BIT  D13_BIT

/* ----------------------------------------------------------------------------
 * UART (Universal Asynchronous Receiver/Transmitter) - Hardware Serial
 *
 * DESCRIPTION:
 * Hardware serial communication using the ATmega328P's built-in UART.
 * This is what Arduino's Serial class uses (Serial.begin(), Serial.print()).
 *
 * UART SPECIFICATIONS:
 * - Baud rates: 300 to 2,000,000 bps (common: 9600, 115200)
 * - Data format: 8 data bits, optional parity, 1-2 stop bits
 * - Full duplex: Can send and receive simultaneously
 * - Connected to USB-to-Serial converter on Arduino boards
 *
 * USAGE EXAMPLE (requires UART library or manual register configuration):
 *   PIN_INPUT(UART_RX);   // RX is input
 *   PIN_OUTPUT(UART_TX);  // TX is output
 *   // Then configure UART registers (UBRRn, UCSRnA/B/C, UDRn)
 *
 * CAUTION: Don't use D0/D1 for general I/O if using Serial communication
 * ---------------------------------------------------------------------------- */
#define UART_RX_PORT D0_PORT
#define UART_RX_DDR  D0_DDR
#define UART_RX_PIN  D0_PIN
#define UART_RX_BIT  D0_BIT

#define UART_TX_PORT D1_PORT
#define UART_TX_DDR  D1_DDR
#define UART_TX_PIN  D1_PIN
#define UART_TX_BIT  D1_BIT

/* ----------------------------------------------------------------------------
 * SPI (Serial Peripheral Interface) - High-Speed Synchronous Serial
 *
 * DESCRIPTION:
 * Hardware SPI communication using the ATmega328P's built-in SPI peripheral.
 * This is what Arduino's SPI class uses (SPI.begin(), SPI.transfer()).
 *
 * SPI SPECIFICATIONS:
 * - Full duplex: Simultaneous send and receive
 * - Master/Slave modes: Arduino typically operates as Master
 * - Clock speeds: Up to 8 MHz (F_CPU/2)
 * - Modes: 4 clock polarity/phase combinations (MODE0-MODE3)
 *
 * PIN FUNCTIONS:
 * - SS (Slave Select): Selects which slave device to communicate with
 * - MOSI (Master Out Slave In): Data from master to slave
 * - MISO (Master In Slave Out): Data from slave to master
 * - SCK (Serial Clock): Clock signal generated by master
 *
 * MASTER MODE CONFIGURATION:
 *   PIN_OUTPUT(SPI_SS);    // SS must be output (even if not used)
 *   PIN_OUTPUT(SPI_MOSI);
 *   PIN_INPUT(SPI_MISO);
 *   PIN_OUTPUT(SPI_SCK);
 *   // Then configure SPI registers (SPCR, SPSR)
 *
 * COMMON DEVICES: SD cards, TFT displays, MAX7219 LED drivers, NRF24L01 radios
 * ---------------------------------------------------------------------------- */
#define SPI_SS_PORT D10_PORT
#define SPI_SS_DDR  D10_DDR
#define SPI_SS_PIN  D10_PIN
#define SPI_SS_BIT  D10_BIT

#define SPI_MOSI_PORT D11_PORT
#define SPI_MOSI_DDR  D11_DDR
#define SPI_MOSI_PIN  D11_PIN
#define SPI_MOSI_BIT  D11_BIT

#define SPI_MISO_PORT D12_PORT
#define SPI_MISO_DDR  D12_DDR
#define SPI_MISO_PIN  D12_PIN
#define SPI_MISO_BIT  D12_BIT

#define SPI_SCK_PORT D13_PORT
#define SPI_SCK_DDR  D13_DDR
#define SPI_SCK_PIN  D13_PIN
#define SPI_SCK_BIT  D13_BIT

/* ----------------------------------------------------------------------------
 * I2C / TWI (Two-Wire Interface) - Low-Speed Multi-Master Serial Bus
 *
 * DESCRIPTION:
 * Hardware I2C communication using the ATmega328P's built-in TWI peripheral.
 * This is what Arduino's Wire class uses (Wire.begin(), Wire.write()).
 *
 * I2C SPECIFICATIONS:
 * - Multi-master, multi-slave: Multiple devices on same 2-wire bus
 * - 7-bit addressing: Up to 127 devices (10-bit mode also available)
 * - Speed modes: Standard (100 kHz), Fast (400 kHz)
 * - Open-drain outputs: Requires external pull-up resistors (4.7kΩ typical)
 *
 * PIN FUNCTIONS:
 * - SDA (Serial Data): Bidirectional data line
 * - SCL (Serial Clock): Clock line (generated by master)
 *
 * CONFIGURATION:
 *   // I2C pins are open-drain, library handles direction automatically
 *   // External pull-ups required on both SDA and SCL (4.7kΩ to 5V)
 *   // Then configure TWI registers (TWBR, TWCR, TWSR, TWDR)
 *
 * COMMON DEVICES: OLED displays, RTC (DS1307/DS3231), sensors (BMP280, BME280,
 * MPU6050), EEPROM (24C256), I/O expanders (PCF8574, MCP23017)
 *
 * NOTE: I2C and ADC cannot be used simultaneously on A4/A5
 * ---------------------------------------------------------------------------- */
#define I2C_SDA_PORT A4_PORT
#define I2C_SDA_DDR  A4_DDR
#define I2C_SDA_PIN  A4_PIN
#define I2C_SDA_BIT  A4_BIT

#define I2C_SCL_PORT A5_PORT
#define I2C_SCL_DDR  A5_DDR
#define I2C_SCL_PIN  A5_PIN
#define I2C_SCL_BIT  A5_BIT

/* ----------------------------------------------------------------------------
 * External Interrupts - Hardware Interrupt Pins
 *
 * DESCRIPTION:
 * ATmega328P has 2 external interrupt pins that can trigger interrupt service
 * routines (ISRs) based on pin state changes. This is what Arduino's
 * attachInterrupt() uses.
 *
 * INTERRUPT SPECIFICATIONS:
 * - INT0 (D2): External Interrupt 0, interrupt vector INT0_vect
 * - INT1 (D3): External Interrupt 1, interrupt vector INT1_vect
 * - Trigger modes: LOW level, CHANGE, FALLING edge, RISING edge
 * - Priority: INT0 has higher priority than INT1
 * - Response time: Typically 4-5 clock cycles from trigger to ISR entry
 *
 * USAGE EXAMPLE:
 *   PIN_INPUT(INT0);
 *   PIN_PULLUP(INT0);
 *   // Configure interrupt registers (EICRA, EIMSK)
 *   // Define ISR: ISR(INT0_vect) { ... }
 *
 * COMMON USES:
 * - Rotary encoders (quadrature decoding)
 * - Button debouncing with immediate response
 * - Pulse counting (RPM measurement, flow meters)
 * - Wake from sleep on pin change
 * ---------------------------------------------------------------------------- */
#define INT0_PORT D2_PORT
#define INT0_DDR  D2_DDR
#define INT0_PIN  D2_PIN
#define INT0_BIT  D2_BIT

#define INT1_PORT D3_PORT
#define INT1_DDR  D3_DDR
#define INT1_PIN  D3_PIN
#define INT1_BIT  D3_BIT

/* ============================================================================
 * PIN MANIPULATION MACROS - HIGH-LEVEL INTERFACE
 * ============================================================================
 *
 * These macros provide a clean, readable interface for GPIO operations without
 * needing to understand the underlying AVR registers. They expand to efficient
 * single-instruction operations.
 */

/* ----------------------------------------------------------------------------
 * PIN_OUTPUT(pin) - Configure pin as OUTPUT
 *
 * DESCRIPTION:
 * Sets the specified pin as an output, allowing you to drive it HIGH or LOW.
 * Equivalent to Arduino's pinMode(pin, OUTPUT).
 *
 * PARAMETERS:
 * @param pin - Pin name (e.g., D13, A0, LED_BUILTIN)
 *
 * USAGE EXAMPLE:
 *   PIN_OUTPUT(D13);        // Set D13 as output
 *   PIN_OUTPUT(LED_BUILTIN); // Set built-in LED as output
 *   PIN_OUTPUT(SPI_MOSI);   // Set SPI MOSI as output
 *
 * EXPANDS TO: DDRx |= (1 << PXn)
 * OPERATION: Sets the corresponding bit in the DDR register to 1
 * ---------------------------------------------------------------------------- */
#define PIN_OUTPUT(pin) ((pin##_DDR) |= (1 << (pin##_BIT)))

/* ----------------------------------------------------------------------------
 * PIN_INPUT(pin) - Configure pin as INPUT
 *
 * DESCRIPTION:
 * Sets the specified pin as an input, allowing you to read its state.
 * Equivalent to Arduino's pinMode(pin, INPUT).
 *
 * PARAMETERS:
 * @param pin - Pin name (e.g., D2, A0, INT0)
 *
 * USAGE EXAMPLE:
 *   PIN_INPUT(D2);          // Set D2 as input
 *   PIN_INPUT(A0);          // Set A0 as digital input (not ADC)
 *   PIN_INPUT(SPI_MISO);    // Set SPI MISO as input
 *
 * EXPANDS TO: DDRx &= ~(1 << PXn)
 * OPERATION: Clears the corresponding bit in the DDR register to 0
 * ---------------------------------------------------------------------------- */
#define PIN_INPUT(pin) ((pin##_DDR) &= ~(1 << (pin##_BIT)))

/* ----------------------------------------------------------------------------
 * PIN_PULLUP(pin) - Enable internal pull-up resistor (INPUT pins only)
 *
 * DESCRIPTION:
 * Enables the internal pull-up resistor on an input pin, pulling it to HIGH
 * when nothing else is driving it. Equivalent to Arduino's pinMode(pin, INPUT_PULLUP).
 *
 * PULL-UP RESISTOR DETAILS:
 * - Resistance: Typically 20-50 kΩ (weak pull-up)
 * - Voltage: Pulls to VCC (5V on Uno/Nano)
 * - Current: ~0.1-0.25 mA when pulled LOW by external device
 * - Use case: Buttons, switches, open-collector/open-drain devices
 *
 * PARAMETERS:
 * @param pin - Pin name (must be configured as INPUT first)
 *
 * USAGE EXAMPLE:
 *   PIN_INPUT(D2);          // Configure as input
 *   PIN_PULLUP(D2);         // Enable pull-up resistor
 *   // Now D2 reads HIGH when button is not pressed (floating)
 *   // Reads LOW when button connects pin to GND
 *
 * EXPANDS TO: PORTx |= (1 << PXn)
 * OPERATION: Sets the corresponding bit in the PORT register to 1
 * NOTE: Pin must be INPUT; on OUTPUT pins, this would set the pin HIGH
 * ---------------------------------------------------------------------------- */
#define PIN_PULLUP(pin) ((pin##_PORT) |= (1 << (pin##_BIT)))

/* ----------------------------------------------------------------------------
 * PIN_NOPULLUP(pin) - Disable internal pull-up resistor
 *
 * DESCRIPTION:
 * Disables the internal pull-up resistor on an input pin, leaving it floating
 * (high-impedance) when nothing is driving it. This is the default state.
 *
 * PARAMETERS:
 * @param pin - Pin name
 *
 * USAGE EXAMPLE:
 *   PIN_INPUT(D2);
 *   PIN_NOPULLUP(D2);       // Explicitly disable pull-up (default state)
 *   // Pin will float when nothing is connected (undefined state)
 *
 * EXPANDS TO: PORTx &= ~(1 << PXn)
 * OPERATION: Clears the corresponding bit in the PORT register to 0
 * ---------------------------------------------------------------------------- */
#define PIN_NOPULLUP(pin) ((pin##_PORT) &= ~(1 << (pin##_BIT)))

/* ----------------------------------------------------------------------------
 * PIN_HIGH(pin) - Write HIGH (5V) to output pin
 *
 * DESCRIPTION:
 * Sets an output pin to HIGH (VCC voltage, typically 5V). Equivalent to
 * Arduino's digitalWrite(pin, HIGH).
 *
 * ELECTRICAL DETAILS:
 * - Output voltage: ~4.7-5V (depends on load)
 * - Maximum current: 40 mA per pin (20 mA recommended)
 * - Maximum total current: 200 mA for all pins combined
 *
 * PARAMETERS:
 * @param pin - Pin name (must be configured as OUTPUT)
 *
 * USAGE EXAMPLE:
 *   PIN_OUTPUT(LED_BUILTIN);
 *   PIN_HIGH(LED_BUILTIN);  // Turn LED on
 *   PIN_HIGH(D13);          // Set D13 to 5V
 *
 * EXPANDS TO: PORTx |= (1 << PXn)
 * OPERATION: Sets the corresponding bit in the PORT register to 1
 * NOTE: If pin is INPUT, this enables the pull-up resistor instead
 * ---------------------------------------------------------------------------- */
#define PIN_HIGH(pin) ((pin##_PORT) |= (1 << (pin##_BIT)))

/* ----------------------------------------------------------------------------
 * PIN_LOW(pin) - Write LOW (0V/GND) to output pin
 *
 * DESCRIPTION:
 * Sets an output pin to LOW (ground voltage, 0V). Equivalent to
 * Arduino's digitalWrite(pin, LOW).
 *
 * ELECTRICAL DETAILS:
 * - Output voltage: ~0-0.5V (depends on load)
 * - Maximum sink current: 40 mA per pin (20 mA recommended)
 *
 * PARAMETERS:
 * @param pin - Pin name (must be configured as OUTPUT)
 *
 * USAGE EXAMPLE:
 *   PIN_OUTPUT(LED_BUILTIN);
 *   PIN_LOW(LED_BUILTIN);   // Turn LED off
 *   PIN_LOW(D13);           // Set D13 to 0V
 *
 * EXPANDS TO: PORTx &= ~(1 << PXn)
 * OPERATION: Clears the corresponding bit in the PORT register to 0
 * NOTE: If pin is INPUT, this disables the pull-up resistor
 * ---------------------------------------------------------------------------- */
#define PIN_LOW(pin) ((pin##_PORT) &= ~(1 << (pin##_BIT)))

/* ----------------------------------------------------------------------------
 * PIN_TOGGLE(pin) - Toggle output pin state (HIGH ↔ LOW)
 *
 * DESCRIPTION:
 * Inverts the current state of an output pin. If HIGH, becomes LOW; if LOW,
 * becomes HIGH. Useful for blinking LEDs or generating square waves.
 * No direct Arduino equivalent (requires reading current state and inverting).
 *
 * PARAMETERS:
 * @param pin - Pin name (must be configured as OUTPUT)
 *
 * USAGE EXAMPLE:
 *   PIN_OUTPUT(LED_BUILTIN);
 *   PIN_HIGH(LED_BUILTIN);
 *   _delay_ms(1000);
 *   PIN_TOGGLE(LED_BUILTIN); // Now LOW
 *   _delay_ms(1000);
 *   PIN_TOGGLE(LED_BUILTIN); // Now HIGH again
 *
 * EXPANDS TO: PORTx ^= (1 << PXn)
 * OPERATION: XORs the corresponding bit in the PORT register
 * EFFICIENCY: Single instruction (1 clock cycle)
 * ---------------------------------------------------------------------------- */
#define PIN_TOGGLE(pin) ((pin##_PORT) ^= (1 << (pin##_BIT)))

/* ----------------------------------------------------------------------------
 * PIN_READ(pin) - Read current state of pin
 *
 * DESCRIPTION:
 * Reads the electrical state of a pin. Returns non-zero if HIGH, zero if LOW.
 * Equivalent to Arduino's digitalRead(pin).
 *
 * READING INPUT PINS:
 * - Reads the actual voltage on the pin
 * - HIGH: Voltage > ~2.5V (VCC × 0.6)
 * - LOW: Voltage < ~2.5V (VCC × 0.6)
 *
 * READING OUTPUT PINS:
 * - Reads the actual pin state (useful for verification)
 * - May differ from PORT register if pin is shorted or overloaded
 *
 * PARAMETERS:
 * @param pin - Pin name
 *
 * RETURN VALUE:
 * - Non-zero (typically 1, 2, 4, 8, 16, 32, 64, or 128) if pin is HIGH
 * - Zero (0) if pin is LOW
 *
 * USAGE EXAMPLE:
 *   PIN_INPUT(D2);
 *   PIN_PULLUP(D2);
 *   if (PIN_READ(D2)) {
 *       // Button not pressed (pull-up keeps pin HIGH)
 *   } else {
 *       // Button pressed (connects pin to GND)
 *   }
 *
 * USAGE EXAMPLE (checking for exact HIGH):
 *   if (PIN_READ(D2) != 0) {  // More explicit
 *       // Pin is HIGH
 *   }
 *
 * EXPANDS TO: (PINx & (1 << PXn))
 * OPERATION: Reads PIN register and masks the corresponding bit
 * RETURNS: The bit value shifted to its position (not normalized to 0 or 1)
 * ---------------------------------------------------------------------------- */
#define PIN_READ(pin) ((pin##_PIN) & (1 << (pin##_BIT)))

/* ============================================================================
 * USAGE EXAMPLES AND PATTERNS
 * ============================================================================
 *
 * EXAMPLE 1: Blinking LED
 * -----------------------
 * #include <util/delay.h>
 * #include "pins.h"
 *
 * int main(void) {
 *     PIN_OUTPUT(LED_BUILTIN);
 *     while (1) {
 *         PIN_TOGGLE(LED_BUILTIN);
 *         _delay_ms(500);
 *     }
 * }
 *
 *
 * EXAMPLE 2: Reading a button with pull-up
 * -----------------------------------------
 * #include "pins.h"
 *
 * int main(void) {
 *     PIN_INPUT(D2);
 *     PIN_PULLUP(D2);
 *     PIN_OUTPUT(LED_BUILTIN);
 *
 *     while (1) {
 *         if (PIN_READ(D2) == 0) {  // Button pressed (active LOW)
 *             PIN_HIGH(LED_BUILTIN);
 *         } else {
 *             PIN_LOW(LED_BUILTIN);
 *         }
 *     }
 * }
 *
 *
 * EXAMPLE 3: Controlling multiple pins together
 * ----------------------------------------------
 * // Set pins D8-D11 as outputs (e.g., for LED bar graph)
 * PIN_OUTPUT(D8);
 * PIN_OUTPUT(D9);
 * PIN_OUTPUT(D10);
 * PIN_OUTPUT(D11);
 *
 * // Light up first 3 LEDs
 * PIN_HIGH(D8);
 * PIN_HIGH(D9);
 * PIN_HIGH(D10);
 * PIN_LOW(D11);
 *
 *
 * EXAMPLE 4: Using special function pins
 * ---------------------------------------
 * // Setup SPI as master
 * PIN_OUTPUT(SPI_SS);
 * PIN_OUTPUT(SPI_MOSI);
 * PIN_INPUT(SPI_MISO);
 * PIN_OUTPUT(SPI_SCK);
 * PIN_HIGH(SPI_SS);  // Deselect slave initially
 *
 * // Setup I2C (pins configured by TWI hardware)
 * // Just ensure external pull-ups are connected to SDA and SCL
 *
 *
 * EXAMPLE 5: External interrupt for button debouncing
 * ----------------------------------------------------
 * #include <avr/interrupt.h>
 * #include "pins.h"
 *
 * volatile uint8_t button_pressed = 0;
 *
 * ISR(INT0_vect) {
 *     button_pressed = 1;
 * }
 *
 * int main(void) {
 *     PIN_INPUT(INT0);
 *     PIN_PULLUP(INT0);
 *
 *     // Configure INT0 to trigger on falling edge
 *     EICRA |= (1 << ISC01);   // Falling edge
 *     EICRA &= ~(1 << ISC00);
 *     EIMSK |= (1 << INT0);    // Enable INT0
 *     sei();                    // Enable global interrupts
 *
 *     while (1) {
 *         if (button_pressed) {
 *             button_pressed = 0;
 *             // Handle button press
 *         }
 *     }
 * }
 */

#endif /* PINS_H */
