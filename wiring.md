# ESP32 Digital Thermometer — Wiring Guide

## Components

- ESP32 DevKit V1
- 1× DHT11 temperature sensor
- 2× 5161AS common-cathode 7-segment displays
- 7× 1kΩ resistors
- 1× 4.7kΩ resistor
- Breadboard and jumper wires

---

## 1. DHT11 Temperature Sensor

Hold the DHT11 with its grille facing you and its pins pointing downward.

| DHT11 Pin | Connection |
|---|---|
| Pin 1 — VCC | ESP32 3V3 |
| Pin 2 — DATA | ESP32 GPIO27 |
| Pin 3 — NC | Leave disconnected |
| Pin 4 — GND | ESP32 GND |

**Pull-up resistor:**

Connect a 4.7kΩ resistor between:
- DHT11 DATA (Pin 2 / GPIO27)
- ESP32 3V3

This keeps the DATA signal pulled HIGH when the sensor isn't actively communicating.

---

## 2. 5161AS 7-Segment Display Pinout

Both displays must be oriented with:
- The display face pointing towards you.
- The decimal point at the bottom-right.

Pin layout:

```text
       10  9  8  7  6
      ┌─────────────┐
      │             │
      │    7-SEG    │
      │             │
      └─────────────┘
        1  2  3  4  5
```

| Pin | Segment |
|---|---|
| 1 | E |
| 2 | D |
| 3 | Common Cathode |
| 4 | C |
| 5 | Decimal Point (DP) |
| 6 | B |
| 7 | A |
| 8 | Common Cathode |
| 9 | F |
| 10 | G |

Pins 3 and 8 are both common cathodes.

---

## 3. Segment Connections

The two displays share the same seven segment signal lines.

Connect each ESP32 GPIO to its corresponding segment on BOTH displays.

Use one 1kΩ resistor on each shared segment line.

| Segment | Display Pin | ESP32 GPIO |
|---|---:|---:|
| A | 7 | GPIO13 |
| B | 6 | GPIO14 |
| C | 4 | GPIO16 |
| D | 2 | GPIO17 |
| E | 1 | GPIO18 |
| F | 9 | GPIO19 |
| G | 10 | GPIO21 |

For each segment:
1. Connect the ESP32 GPIO to one side of a 1kΩ resistor.
2. Connect the other side of the resistor to the corresponding segment pin on BOTH displays.

The two displays' matching segment pins must be connected together.

Example for segment A:

```text
ESP32 GPIO13
     |
   [1kΩ]
     |
     +-------- Display 1 Pin 7 (A)
     |
     +-------- Display 2 Pin 7 (A)
```

Repeat this for segments B, C, D, E, F and G.

**Important:** Do not use separate resistors for each display. Each shared segment line uses one 1kΩ resistor.

---

## 4. Display Common Cathode Connections

The common cathodes control which display is currently active.

### Display 1

- Join Pin 3 and Pin 8 together.
- Connect the joined pins to ESP32 GPIO25.

### Display 2

- Join Pin 3 and Pin 8 together.
- Connect the joined pins to ESP32 GPIO26.

```text
Display 1:
Pin 3 ----+
          +---- ESP32 GPIO25
Pin 8 ----+

Display 2:
Pin 3 ----+
          +---- ESP32 GPIO26
Pin 8 ----+
```

Do NOT connect these common cathode pins directly to GND. The ESP32 controls them during display multiplexing.

---

## 5. Decimal Point

The decimal point is not used in this project.

- Display 1 Pin 5: Leave disconnected.
- Display 2 Pin 5: Leave disconnected.

---

## 6. Complete ESP32 Pin Reference

| ESP32 GPIO | Connected Component |
|---|---|
| GPIO13 | Segment A |
| GPIO14 | Segment B |
| GPIO16 | Segment C |
| GPIO17 | Segment D |
| GPIO18 | Segment E |
| GPIO19 | Segment F |
| GPIO21 | Segment G |
| GPIO25 | Display 1 Common Cathode |
| GPIO26 | Display 2 Common Cathode |
| GPIO27 | DHT11 DATA |
| 3V3 | DHT11 VCC and 4.7kΩ pull-up |
| GND | DHT11 GND |

---

## 7. How the Displays Work

Both displays share the same segment connections. The ESP32 uses a technique called **multiplexing** to control them separately.

- GPIO25 activates the first display.
- GPIO26 activates the second display.
- The ESP32 switches between them rapidly.
- Because switching happens quickly, both digits appear to be on simultaneously.

The common cathode is active LOW, while the segment signals are active HIGH.

---

## Important Notes

- Double-check the display pin orientation before wiring.
- Make sure both displays are common-cathode 5161AS models.
- Keep the 1kΩ resistors on the seven shared segment lines.
- Keep the 4.7kΩ pull-up resistor on the DHT11 DATA line.
- Disconnect USB power before changing wiring.
- Never connect ESP32 GPIO pins directly to 5V.

BUILD • BREAK • REBUILD
— AK74
