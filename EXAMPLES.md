
---

### Project 1: Alternating Dual LED Blink
This project uses the built-in LED (`D13`) and one external LED (`D12`).

**The Circuit:**
1.  **LED 1 (Built-in):** Already connected to **D13** on your board.
2.  **LED 2 (External):** 
    *   Connect a **220Ω resistor** to **D12**.
    *   Connect the **Anode** (longer leg) of the LED to the resistor.
    *   Connect the **Cathode** (shorter leg) of the LED to **GND**.

**The Code:**
```c
#ifndef F_CPU
#define F_CPU 16000000UL // 16MHz clock speed for Uno/Nano
#endif

#include <util/delay.h>
#include "pins.h"

int main(void) {
    // Initialize pins as outputs
    PIN_OUTPUT(D13);
    PIN_OUTPUT(D12);

    while (1) {
        // LED 1 ON, LED 2 OFF
        PIN_HIGH(D13);
        PIN_LOW(D12);
        _delay_ms(500);

        // LED 1 OFF, LED 2 ON
        PIN_LOW(D13);
        PIN_HIGH(D12);
        _delay_ms(500);
    }
}
```

---

### Project 2: Button-Controlled Toggle (Interactive)
This example demonstrates reading an input with the internal pull-up resistor enabled.

**The Circuit:**
1.  **LED:** Connect to **D13** (Built-in).
2.  **Button:** 
    *   Connect one side of a tactile button to **D2**.
    *   Connect the other side to **GND**.
    *   *No external resistor is needed because we use `PIN_PULLUP`.*

**The Code:**
```c
#include <util/delay.h>
#include "pins.h"

int main(void) {
    PIN_OUTPUT(D13);
    
    // Setup Button on D2
    PIN_INPUT(D2);
    PIN_PULLUP(D2); // Pin is HIGH until button is pressed

    while (1) {
        // PIN_READ returns 0 when the button connects D2 to GND
        if (PIN_READ(D2) == 0) {
            PIN_HIGH(D13);     // LED ON while pressed
        } else {
            PIN_LOW(D13);      // LED OFF otherwise
        }
    }
}
```

---

### Project 3: The "Larson Scanner" (4-LED Sequence)
A classic "Knight Rider" style effect using 4 pins on Port B.

**The Circuit:**
*   Connect 4 LEDs (with resistors) to pins **D8, D9, D10, and D11**.

**The Code:**
```c
#include <util/delay.h>
#include "pins.h"

int main(void) {
    // Initialize the row
    PIN_OUTPUT(D8); PIN_OUTPUT(D9); PIN_OUTPUT(D10); PIN_OUTPUT(D11);

    while (1) {
        // Scan Forward
        PIN_HIGH(D8);  _delay_ms(100); PIN_LOW(D8);
        PIN_HIGH(D9);  _delay_ms(100); PIN_LOW(D9);
        PIN_HIGH(D10); _delay_ms(100); PIN_LOW(D10);
        PIN_HIGH(D11); _delay_ms(100); PIN_LOW(D11);
        
        // Scan Backward
        PIN_HIGH(D10); _delay_ms(100); PIN_LOW(D10);
        PIN_HIGH(D9);  _delay_ms(100); PIN_LOW(D9);
    }
}
```

---

### Project 4: Software PWM (Dimming)
Since your header handles digital I/O, you can simulate PWM (analog output) on **any** pin by rapidly toggling the state.

**The Code:**
```c
#include <util/delay.h>
#include "pins.h"

void manual_pwm(int duty_cycle) {
    PIN_HIGH(D13);
    for(int i=0; i < duty_cycle; i++) _delay_us(10);
    
    PIN_LOW(D13);
    for(int i=0; i < (100 - duty_cycle); i++) _delay_us(10);
}

int main(void) {
    PIN_OUTPUT(D13);

    while (1) {
        // Fade Up
        for (int brightness = 0; brightness < 100; brightness++) {
            for(int repeat = 0; repeat < 10; repeat++) manual_pwm(brightness);
        }
        // Fade Down
        for (int brightness = 100; brightness > 0; brightness--) {
            for(int repeat = 0; repeat < 10; repeat++) manual_pwm(brightness);
        }
    }
}
```

---

### Compiling and Uploading
Since you are avoiding the Arduino IDE, you should use `avr-gcc` and `avrdude`. Here is a quick command-line workflow (assuming your file is named `main.c`):

1.  **Compile:**
    `avr-gcc -Wall -Os -mmcu=atmega328p -DF_CPU=16000000UL main.c -o main.elf`
2.  **Convert to Hex:**
    `avr-objcopy -O ihex main.elf main.hex`
3.  **Upload (Change COM3 to your actual port):**
    `avrdude -c arduino -p m328p -P COM3 -b 115200 -U flash:w:main.hex:i`

### Why this is better than Arduino's `digitalWrite`:
In the Arduino IDE, `digitalWrite(13, HIGH)` takes about **50 to 60 clock cycles** because it has to look up the pin in an array at runtime. 
Using your `PIN_HIGH(D13)` macro, the compiler turns this into a **single instruction** (`sbi 0x05, 5`) which takes exactly **1 clock cycle**. Your code is 50x more efficient.
