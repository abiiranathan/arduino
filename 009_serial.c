/**
 * @file main.c
 * @brief Serial Monitor Demo - Distance Sensor with Real-time Reporting
 *
 * HARDWARE SETUP:
 *
 * HC-SR04 Ultrasonic Sensor:
 *   VCC  → 5V
 *   GND  → GND
 *   TRIG → D9 (PB1)
 *   ECHO → D10 (PB2)
 *
 * Potentiometer (10kΩ):
 *   Left pin   → GND
 *   Middle pin → A0
 *   Right pin  → 5V
 *
 * LED:
 *   Built-in LED on D13
 *
 * USB Connection:
 *   Connect Arduino to computer via USB
 *   Open Arduino IDE Serial Monitor or any serial terminal
 *   Set baud rate to 9600
 *
 * OPERATION:
 * This program demonstrates the serial library by creating an interactive
 * distance monitoring system with serial output and command input:
 *
 * 1. Continuously measures distance with HC-SR04
 * 2. Reports distance to Serial Monitor in real-time
 * 3. Adjustable threshold via potentiometer
 * 4. LED indicates proximity warnings
 * 5. Interactive commands via Serial Monitor:
 *    - "info" - Display system information
 *    - "reset" - Reset statistics
 *    - "diag" - Run sensor diagnostics
 *    - "led on" - Turn LED on
 *    - "led off" - Turn LED off
 *    - "help" - Show available commands
 *
 * ARDUINO IDE SERIAL MONITOR SETUP:
 * 1. Upload program to Arduino
 * 2. Tools → Serial Monitor (or Ctrl+Shift+M)
 * 3. Set baud rate to 9600
 * 4. Set line ending to "Newline" or "Both NL & CR"
 * 5. Type commands and press Enter
 */

#include <string.h>
#include <util/delay.h>
#include "adc.h"
#include "hcsr04.h"
#include "pins.h"
#include "serial.h"

/** Update interval for distance readings (milliseconds) */
#define UPDATE_INTERVAL_MS 500

/** Command buffer size */
#define CMD_BUFFER_SIZE 32

/** HC-SR04 pin definitions for diagnostics (D9=PB1, D10=PB2) */
#define TRIG_PORT PORTB
#define TRIG_DDR  DDRB
#define TRIG_BIT  PB1
#define ECHO_PORT PORTB
#define ECHO_PIN  PINB
#define ECHO_BIT  PB2

/** Statistics structure */
typedef struct {
    uint32_t measurement_count;
    uint16_t min_distance;
    uint16_t max_distance;
    uint32_t total_distance; /* For calculating average */
} stats_t;

static stats_t stats = {0, 9999, 0, 0};

/**
 * Runs diagnostic tests on the HC-SR04 sensor.
 */
static void run_diagnostics(void) {
    serial_println("");
    serial_println("========================================");
    serial_println("  HC-SR04 Diagnostics");
    serial_println("========================================");

    /* Test 1: Check TRIG pin */
    serial_print("1. Testing TRIG pin (D9/PB1)... ");
    TRIG_PORT |= (1 << TRIG_BIT); /* HIGH */
    _delay_ms(10);
    TRIG_PORT &= ~(1 << TRIG_BIT); /* LOW */
    serial_println("OK");

    /* Test 2: Check ECHO pin can be read */
    serial_print("2. Testing ECHO pin (D10/PB2) reading... ");
    if ((ECHO_PIN & (1 << ECHO_BIT)) == 0) {
        serial_println("OK (LOW)");
    } else {
        serial_println("OK (HIGH - might indicate wiring issue)");
    }

    /* Test 3: Send trigger and check for echo response */
    serial_println("3. Sending trigger pulse...");
    TRIG_PORT |= (1 << TRIG_BIT); /* HIGH */
    _delay_us(10);
    TRIG_PORT &= ~(1 << TRIG_BIT); /* LOW */

    /* Wait briefly and check if ECHO ever goes HIGH */
    uint16_t timeout = 0;
    serial_print("   Waiting for ECHO to go HIGH... ");
    while ((ECHO_PIN & (1 << ECHO_BIT)) == 0 && timeout < 10000) {
        _delay_us(1);
        timeout++;
    }

    if (timeout >= 10000) {
        serial_println("FAILED!");
        serial_println("   ECHO pin never went HIGH.");
        serial_println("   Possible issues:");
        serial_println("   - Sensor not powered (check 5V/GND)");
        serial_println("   - ECHO pin not connected to D10");
        serial_println("   - TRIG pin not connected to D9");
        serial_println("   - Faulty sensor");
        serial_println("");
        serial_println("   Double-check wiring:");
        serial_println("   HC-SR04 VCC  -> Arduino 5V");
        serial_println("   HC-SR04 TRIG -> Arduino D9");
        serial_println("   HC-SR04 ECHO -> Arduino D10");
        serial_println("   HC-SR04 GND  -> Arduino GND");
    } else {
        serial_print("OK (responded after ");
        serial_print_uint(timeout);
        serial_println(" us)");

        /* Measure how long it stays HIGH */
        timeout = 0;
        while ((ECHO_PIN & (1 << ECHO_BIT)) != 0 && timeout < 30000) {
            _delay_us(1);
            timeout++;
        }
        serial_print("   ECHO pulse width: ");
        serial_print_uint(timeout);
        serial_println(" us");

        /* Calculate distance */
        uint16_t distance = timeout / 58;
        serial_print("   Calculated distance: ");
        serial_print_uint(distance);
        serial_println(" cm");

        if (distance < 2 || distance > 400) {
            serial_println("   WARNING: Distance out of range");
            serial_println("   Make sure object is 2-400 cm away");
        } else {
            serial_println("   Sensor appears to be working!");
        }
    }

    serial_println("========================================");
    serial_println("");
    serial_println("");
    serial_println("==========================================");
    serial_println("  Distance Monitor - Available Commands");
    serial_println("==========================================");
    serial_println("  help      - Show this help message");
    serial_println("  info      - Display system information");
    serial_println("  stats     - Show measurement statistics");
    serial_println("  reset     - Reset statistics");
    serial_println("  led on    - Turn LED on");
    serial_println("  led off   - Turn LED off");
    serial_println("  led blink - Blink LED");
    serial_println("==========================================");
    serial_println("");
}

/**
 * Prints system information.
 */
static void print_info(void) {
    serial_println("");
    serial_println("========================================");
    serial_println("  System Information");
    serial_println("========================================");
    serial_println("  Device: ATmega328P (Arduino Uno/Nano)");
    serial_print("  Clock: ");
    serial_print_ulong(F_CPU);
    serial_println(" Hz");
    serial_println("  Sensor: HC-SR04 Ultrasonic");
    serial_println("  Range: 2-400 cm");
    serial_println("  Baud Rate: 9600");
    serial_println("========================================");
    serial_println("");
}

/**
 * Prints measurement statistics.
 */
static void print_stats(void) {
    serial_println("");
    serial_println("========================================");
    serial_println("  Measurement Statistics");
    serial_println("========================================");
    serial_print("  Total Measurements: ");
    serial_print_ulong(stats.measurement_count);
    serial_println("");

    if (stats.measurement_count > 0) {
        serial_print("  Minimum Distance: ");
        serial_print_uint(stats.min_distance);
        serial_println(" cm");

        serial_print("  Maximum Distance: ");
        serial_print_uint(stats.max_distance);
        serial_println(" cm");

        serial_print("  Average Distance: ");
        uint16_t avg = (uint16_t)(stats.total_distance / stats.measurement_count);
        serial_print_uint(avg);
        serial_println(" cm");
    } else {
        serial_println("  No measurements recorded yet");
    }
    serial_println("========================================");
    serial_println("");
}

/**
 * Resets measurement statistics.
 */
static void reset_stats(void) {
    stats.measurement_count = 0;
    stats.min_distance      = 9999;
    stats.max_distance      = 0;
    stats.total_distance    = 0;
    serial_println("Statistics reset.");
}

/**
 * Updates statistics with new measurement.
 */
static void update_stats(uint16_t distance) {
    if (distance > 0 && distance < 400) {
        stats.measurement_count++;
        stats.total_distance += distance;

        if (distance < stats.min_distance) {
            stats.min_distance = distance;
        }
        if (distance > stats.max_distance) {
            stats.max_distance = distance;
        }
    }
}

/**
 * Processes commands received from Serial Monitor.
 */
static void process_command(const char* cmd) {
    if (cmd[0] == '\0') {
        return; /* Empty command */
    }

    /* Convert to lowercase for case-insensitive comparison */
    char cmd_lower[CMD_BUFFER_SIZE];
    uint8_t i = 0;
    while (cmd[i] && i < CMD_BUFFER_SIZE - 1) {
        cmd_lower[i] = (cmd[i] >= 'A' && cmd[i] <= 'Z') ? (cmd[i] + 32) : cmd[i];
        i++;
    }
    cmd_lower[i] = '\0';

    /* Parse and execute commands */
    if (strcmp(cmd_lower, "info") == 0) {
        print_info();
    } else if (strcmp(cmd_lower, "stats") == 0) {
        print_stats();
    } else if (strcmp(cmd_lower, "reset") == 0) {
        reset_stats();
    } else if (strcmp(cmd_lower, "diag") == 0) {
        run_diagnostics();
    } else if (strcmp(cmd_lower, "led on") == 0) {
        PIN_HIGH(LED_BUILTIN);
        serial_println("LED turned ON");
    } else if (strcmp(cmd_lower, "led off") == 0) {
        PIN_LOW(LED_BUILTIN);
        serial_println("LED turned OFF");
    } else if (strcmp(cmd_lower, "led blink") == 0) {
        serial_println("Blinking LED 5 times...");
        for (uint8_t j = 0; j < 5; j++) {
            PIN_HIGH(LED_BUILTIN);
            _delay_ms(200);
            PIN_LOW(LED_BUILTIN);
            _delay_ms(200);
        }
        serial_println("Done.");
    } else {
        serial_print("Unknown command: ");
        serial_println(cmd);
        serial_println("Type 'help' for available commands.");
    }
}

/**
 * Main program entry point.
 * @return Never returns (infinite loop).
 */
int main(void) {
    char cmd_buffer[CMD_BUFFER_SIZE];

    /* Initialize hardware */
    PIN_OUTPUT(LED_BUILTIN);
    adc_init(ADC_REF_AVCC, ADC_PRESCALER_128);
    hcsr04_init();
    serial_init(9600); /* Must match Serial Monitor baud rate */

    /* Startup delay */
    _delay_ms(1000);

    /* Print welcome message */
    serial_println("");
    serial_println("==========================================");
    serial_println("  Distance Monitor v1.0");
    serial_println("  Type 'help' for available commands");
    serial_println("==========================================");
    serial_println("");

    /* Blink LED to indicate ready */
    for (uint8_t i = 0; i < 3; i++) {
        PIN_HIGH(LED_BUILTIN);
        _delay_ms(100);
        PIN_LOW(LED_BUILTIN);
        _delay_ms(100);
    }

    serial_println("System ready. Starting measurements...");
    serial_println("");

    /* Main loop */
    while (1) {
        /* Read potentiometer for threshold (5-100 cm) */
        uint16_t pot_value    = adc_read(A0_ADC);
        uint16_t threshold_cm = 5 + (uint16_t)(((uint32_t)pot_value * 95) >> 10);

        /* Measure distance */
        uint16_t distance_cm = hcsr04_read_cm();

        /* Update statistics */
        update_stats(distance_cm);

        /* Print distance reading */
        serial_print("Distance: ");
        if (distance_cm > 0 && distance_cm < 400) {
            serial_print_uint(distance_cm);
            serial_print(" cm | Threshold: ");
            serial_print_uint(threshold_cm);
            serial_print(" cm | ");

            /* Print status */
            if (distance_cm <= threshold_cm) {
                serial_print("WARNING - Too close!");
                PIN_HIGH(LED_BUILTIN);
            } else if (distance_cm <= threshold_cm + 10) {
                serial_print("CAUTION - Approaching threshold");
                PIN_TOGGLE(LED_BUILTIN);
            } else {
                serial_print("OK - Safe distance");
                PIN_LOW(LED_BUILTIN);
            }
        } else {
            serial_print("-- Out of range --");
            PIN_LOW(LED_BUILTIN);
        }
        serial_println("");

        /* Check for serial commands (non-blocking) */
        if (serial_available()) {
            uint8_t len = serial_read_line(cmd_buffer, sizeof(cmd_buffer));
            if (len > 0) {
                serial_print("> ");
                serial_println(cmd_buffer);
                process_command(cmd_buffer);
            }
        }

        /* Delay before next reading */
        _delay_ms(UPDATE_INTERVAL_MS);
    }

    return 0;
}
