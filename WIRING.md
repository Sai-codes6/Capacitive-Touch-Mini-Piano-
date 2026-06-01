# Hardware Schematic & Wiring Guide

This is the full build guide for the Capacitive Touch Mini-Piano. Read it
start to finish before you pick up the soldering iron — the resistor placement
is the one part people get wrong.

## How the capacitive sensing works (the 30-second version)

The `CapacitiveSensor` library uses two pins per sensor: a **send** pin and a
**receive** pin, with a **high-value resistor** between them. The send pin
toggles HIGH, and the library measures how long the receive pin takes to follow
it. A bare wire on the receive pin acts as a tiny capacitor against your body.
When you touch it, that capacitance jumps, the receive pin charges more slowly,
and the timing value shoots up. That spike is what the firmware reads as a "key
press."

I share **one send pin (D2)** across all seven keys to keep the wiring simple,
and give each key its **own receive pin (D3–D9)**.

The resistor sets the sensitivity:

| Resistor | Behaviour                                              |
|---------:|--------------------------------------------------------|
| 1M ohm   | Very sensitive, but noisy — needs a hard touch         |
| **10M ohm** | **Good all-round choice — what this build uses**    |
| 40M ohm  | So sensitive it triggers from a hover, often too jumpy |

## ASCII schematic

```
                              ARDUINO NANO
                         (USB / battery powered)

        D2  (SEND, shared by all 7 sensors)
         |
         *------*------*------*------*------*------*------*
         |      |      |      |      |      |      |      |
       [10M]  [10M]  [10M]  [10M]  [10M]  [10M]  [10M]    (resistor per key)
         |      |      |      |      |      |      |
        D3     D4     D5     D6     D7     D8     D9       (receive pins)
         |      |      |      |      |      |      |
       wire   wire   wire   wire   wire   wire   wire     (jumper-wire "keys")
       "Sa"   "Re"   "Ga"   "Ma"   "Pa"   "Dha"  "Ni"


        D11 -----(+)  PIEZO BUZZER  (-)----- GND
```

Read each column top to bottom: send pin D2 → 10M resistor → receive pin →
jumper wire you actually touch.

## Pin map

| Arduino Nano pin | Connects to                                  | Role                     |
|------------------|----------------------------------------------|--------------------------|
| D2               | One leg of **all seven** 10M resistors        | Shared SEND pin          |
| D3               | Other leg of resistor #1 **+** jumper "Sa"    | RECEIVE — Sa  (261 Hz)   |
| D4               | Other leg of resistor #2 **+** jumper "Re"    | RECEIVE — Re  (294 Hz)   |
| D5               | Other leg of resistor #3 **+** jumper "Ga"    | RECEIVE — Ga  (329 Hz)   |
| D6               | Other leg of resistor #4 **+** jumper "Ma"    | RECEIVE — Ma  (349 Hz)   |
| D7               | Other leg of resistor #5 **+** jumper "Pa"    | RECEIVE — Pa  (392 Hz)   |
| D8               | Other leg of resistor #6 **+** jumper "Dha"   | RECEIVE — Dha (440 Hz)   |
| D9               | Other leg of resistor #7 **+** jumper "Ni"    | RECEIVE — Ni  (494 Hz)   |
| D11              | Piezo buzzer (+) leg                          | Buzzer output            |
| GND              | Piezo buzzer (-) leg                          | Ground                   |

## Step-by-step build

1. **Place the Nano** on the breadboard straddling the centre channel so each
   pin lands on its own row.

2. **Lay down the send rail.** Run a jumper from **D2** to a free row, and from
   there to one of the breadboard's long power rails. This rail is your shared
   send line — every resistor will tap off it. (Use a power rail purely as a
   convenient bus; it is *not* connected to +5V or GND.)

3. **Wire the seven resistors.** For each key, push one leg of a **10M ohm**
   resistor into the send rail and the other leg into a fresh row. Repeat until
   all seven resistors hang off the send rail.

4. **Connect the receive pins.** From the free leg of resistor #1, run a jumper
   to **D3**. Resistor #2 to **D4**, and so on through resistor #7 to **D9**.
   Order matters — it has to match the firmware (D3 = Sa … D9 = Ni).

5. **Add the keys.** Into each receive row (the same row as the resistor's free
   leg), push one more jumper wire. The **free end of that jumper is the key you
   touch.** Strip ~1 cm of insulation off the tip, or leave a blob of solder, so
   there's bare metal to press. Spread the seven key tips out in a row like
   piano keys.

6. **Wire the buzzer.** Put the piezo buzzer across the centre channel. Connect
   its **(+)** leg to **D11** and its **(-)** leg to **GND**. Use a *passive*
   piezo buzzer/element — `tone()` drives the frequency itself, so an active
   buzzer (which only beeps one fixed pitch) will not play the scale.

7. **Power up** over USB and move on to calibration.

## Calibration

Capacitive readings depend on wire length, humidity, and how you power the
board, so the threshold needs a quick tune on your own setup:

1. Upload `piano.ino`, open **Serial Monitor at 9600 baud**.
2. Touch each key and watch the `reading=` value. Note the resting number and
   the touched number.
3. In the firmware set `TOUCH_THRESHOLD` roughly halfway between them.
4. Re-upload. Notes firing on their own → raise the threshold. Dead keys →
   lower it.

## Troubleshooting

- **All keys trigger at once / ghost notes:** threshold too low, or the send
  rail is shorting to GND/5V. Check step 2.
- **No response from one key:** that resistor leg or receive jumper isn't
  seated. Reseat both ends in the same row.
- **Buzzer clicks but won't change pitch:** you've got an active buzzer. Swap in
  a passive piezo element.
- **Readings drift over a few seconds:** expected with capacitive sensing — the
  firmware disables auto-recalibration, so just tap the Nano's reset button to
  re-zero.
