/*
  Capacitive Touch Mini-Piano
  ---------------------------
  A 7-key mini-piano for the Arduino Nano. Each "key" is just a bare jumper
  wire that the CapacitiveSensor library watches for a touch. When I press a
  key, the matching note from the Indian sargam scale (Sa Re Ga Ma Pa Dha Ni)
  is played on a piezo buzzer using the built-in tone() function.

  Library required:
    CapacitiveSensor by Paul Bagder / Paul Stoffregen
    Install it from the Arduino IDE:  Tools > Manage Libraries > search
    "CapacitiveSensor".

  Wiring in one line (full details live in WIRING.md):
    - D2 is the common SEND pin shared by every sensor.
    - D3..D9 are the seven RECEIVE pins, one per key.
    - A 10M ohm resistor bridges D2 and each receive pin.
    - The jumper-wire "key" clips onto each receive pin.
    - The piezo buzzer sits between D11 and GND.

  Author: Sai
*/

#include <CapacitiveSensor.h>

// ----------------------------------------------------------------------------
// Pin configuration
// ----------------------------------------------------------------------------
#define SEND_PIN     2     // Shared send pin for all capacitive sensors
#define BUZZER_PIN   11    // Piezo buzzer output
#define NUM_KEYS     7     // Sa Re Ga Ma Pa Dha Ni

// ----------------------------------------------------------------------------
// Touch tuning
//   SENSE_SAMPLES   -> how many times capacitiveSensor() samples per read.
//                      More samples = steadier reading, slightly slower loop.
//   TOUCH_THRESHOLD -> a key counts as "pressed" once its reading climbs above
//                      this number. This is the value I tweak most often after
//                      watching the Serial Monitor (see the calibration notes
//                      at the bottom of this file).
// ----------------------------------------------------------------------------
#define SENSE_SAMPLES    30
#define TOUCH_THRESHOLD  800L

// ----------------------------------------------------------------------------
// One CapacitiveSensor object per key. They all share SEND_PIN (D2) and each
// owns its own receive pin (D3..D9). The receive pin is where the jumper-wire
// key is attached.
// ----------------------------------------------------------------------------
CapacitiveSensor keys[NUM_KEYS] = {
  CapacitiveSensor(SEND_PIN, 3),   // Sa
  CapacitiveSensor(SEND_PIN, 4),   // Re
  CapacitiveSensor(SEND_PIN, 5),   // Ga
  CapacitiveSensor(SEND_PIN, 6),   // Ma
  CapacitiveSensor(SEND_PIN, 7),   // Pa
  CapacitiveSensor(SEND_PIN, 8),   // Dha
  CapacitiveSensor(SEND_PIN, 9)    // Ni
};

// Frequencies in Hz for the sargam scale, in the same order as the keys above.
const int noteFrequency[NUM_KEYS] = { 261, 294, 329, 349, 392, 440, 494 };

// Human-readable names, handy on the Serial Monitor while debugging.
const char* noteName[NUM_KEYS] = { "Sa", "Re", "Ga", "Ma", "Pa", "Dha", "Ni" };

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);

  // Turn OFF the library's auto-recalibration. By default the sensor slowly
  // re-zeros its own baseline, which can quietly swallow a long key press.
  // Disabling it keeps held notes reliable. To recalibrate, I just press the
  // reset button on the Nano.
  for (int i = 0; i < NUM_KEYS; i++) {
    keys[i].set_CS_AutocaL_Millis(0xFFFFFFFF);
  }

  Serial.println(F("Capacitive Touch Mini-Piano ready."));
}

void loop() {
  long bestReading = TOUCH_THRESHOLD;  // a key must beat this to register
  int  activeKey   = -1;               // -1 means "nothing pressed"

  // Walk every key, take a reading, and remember the strongest touch.
  // Choosing the strongest reading means accidentally brushing a neighbouring
  // wire won't override the key I'm actually holding.
  for (int i = 0; i < NUM_KEYS; i++) {
    long reading = keys[i].capacitiveSensor(SENSE_SAMPLES);

    if (reading > bestReading) {
      bestReading = reading;
      activeKey   = i;
    }
  }

  if (activeKey >= 0) {
    // A key is being held -> sound its note.
    tone(BUZZER_PIN, noteFrequency[activeKey]);

    Serial.print(noteName[activeKey]);
    Serial.print(F("  ("));
    Serial.print(noteFrequency[activeKey]);
    Serial.print(F(" Hz)  reading="));
    Serial.println(bestReading);
  } else {
    // Nothing pressed -> silence.
    noTone(BUZZER_PIN);
  }
}

/*
  CALIBRATION NOTES
  -----------------
  1. Upload the sketch and open the Serial Monitor at 9600 baud.
  2. Touch each key one at a time and watch the "reading=" value.
  3. Note the resting (untouched) value and the touched value. A real touch
     should be many times larger than the resting noise.
  4. Set TOUCH_THRESHOLD comfortably between the two, roughly:
        TOUCH_THRESHOLD = (resting_value + touched_value) / 2
  5. Re-upload. If notes trigger on their own, raise the threshold. If keys
     feel unresponsive, lower it.

  What changes the numbers: resistor value (1M = very sensitive but noisy,
  10M = a solid all-rounder, 40M = touch-from-a-distance), wire length, and
  whether the Nano is powered from USB or a battery. Recalibrate after any
  change to the hardware.
*/
