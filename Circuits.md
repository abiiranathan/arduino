### Project 1: Alternating Dual LED Blink

**Components Needed:**
- Arduino Uno/Nano (or compatible ATMega328P board)
- 1 external LED (any color)
- 1 × 220Ω resistor (or 330Ω)
- Jumper wires
- Breadboard (optional, but recommended)

**Step-by-Step Breadboard Setup:**

1. Place your Arduino board next to or on the breadboard.

2. The built-in LED is already connected to digital pin 13 (D13) — no extra wiring needed for it.

3. For the external LED on D12:
   - Insert the 220Ω resistor into the breadboard: one leg into a row connected to Arduino pin D12 (digital pin 12).
   - Connect the other leg of the resistor to another row on the breadboard — this will be the anode connection point.
   - Insert the external LED: longer leg (anode) into the same row as the free end of the resistor, shorter leg (cathode) into a different row.
   - Use a jumper wire to connect the cathode row to any GND pin on the Arduino (there are several GND pins).

4. Double-check polarity: Current should flow from D12 → resistor → LED anode → LED cathode → GND.

5. Power the Arduino via USB or external supply.

When uploaded, the built-in LED (on the board) and the external LED will alternate blinking every 500ms.

### Project 2: Button-Controlled Toggle (LED on while button pressed)

**Components Needed:**
- Arduino Uno/Nano
- 1 tactile push button (4-pin or 2-pin)
- Jumper wires
- Breadboard

**Step-by-Step Breadboard Setup:**

1. Place the Arduino and breadboard as before.

2. The LED used here is the built-in one on D13 — no external LED or resistor needed.

3. For the button on D2:
   - Insert the tactile button onto the breadboard. It usually straddles the center gap, with two legs on each side.
   - Connect one side (any two opposite pins — they are internally connected) directly to Arduino digital pin D2 using a jumper wire.
   - Connect the opposite side (the other two pins) directly to a GND pin on the Arduino using another jumper wire.

4. No external pull-up or pull-down resistor is required — the code enables the internal pull-up resistor, so the pin reads HIGH when the button is not pressed, and LOW when pressed (shorting to GND).

5. Power the Arduino.

When uploaded, pressing the button will turn the built-in LED on; releasing it will turn the LED off.

### Project 3: Larson Scanner (Knight Rider effect with 4 LEDs)

**Components Needed:**
- Arduino Uno/Nano
- 4 LEDs (same or different colors)
- 4 × 220Ω resistors (or 330Ω)
- Jumper wires
- Breadboard

**Step-by-Step Breadboard Setup:**

1. Align the 4 LEDs in a straight row on the breadboard for the classic scanner look.

2. For each LED (connected to D8, D9, D10, D11):
   - Insert a 220Ω resistor: one leg connected to the corresponding Arduino digital pin (D8 → first LED, D9 → second, etc.).
   - Connect the other leg of the resistor to the anode (longer leg) of its LED.
   - Connect the cathode (shorter leg) of each LED to a common ground rail on the breadboard.
   - Use a single jumper wire from the ground rail to any GND pin on the Arduino (all cathodes share the same GND).

3. Wiring summary:
   - D8 → resistor → LED1 anode; LED1 cathode → GND rail
   - D9 → resistor → LED2 anode; LED2 cathode → GND rail
   - D10 → resistor → LED3 anode; LED3 cathode → GND rail
   - D11 → resistor → LED4 anode; LED4 cathode → GND rail
   - GND rail → Arduino GND

4. Ensure all LED polarities are correct (anode to resistor, cathode to GND).

5. Power the Arduino.

When uploaded, the LEDs will light up one at a time, sweeping left to right, then right to left (skipping the ends on the return for the classic effect).

### Project 4: Software PWM (Fading/Dimming the built-in LED)

**Components Needed:**
- Arduino Uno/Nano only (uses the built-in LED)

**Step-by-Step Setup:**

1. No external components or breadboard wiring required!

2. The code performs software-based PWM (rapid on/off toggling) directly on the built-in LED connected to D13.

3. Simply power the Arduino via USB or external supply.

When uploaded, the built-in LED will smoothly fade from off to full brightness, then back down, repeating continuously.

**Notes for All Projects:**
- Always double-check pin numbers on your specific board (Arduino Uno pinout: D0–D13 on the digital side).
- Use a breadboard's power and ground rails to keep wiring tidy, especially when sharing GND.
- If using an Arduino Nano, the pin labeling is similar, but the board is smaller — ensure secure connections.
- For safety, unplug power while making changes to avoid shorts.
- These setups are very low power — no additional power supply beyond USB is needed.

Enjoy building these bare-metal AVR projects! They demonstrate efficient direct port manipulation without the Arduino framework overhead.
