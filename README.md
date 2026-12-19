#  ESP32 Digital Thermometer

A tiny digital thermometer built with an **ESP32**, a **DHT11**, and two 7-segment displays.

No fancy stuff. Just temperature, two digits, and a questionable amount of breadboard debugging.

##  What it does

- Reads temperature using the DHT11.
- Displays the temperature in °C.
- Uses two 5161AS common-cathode 7-segment displays.
- Updates the sensor reading every 2 seconds.

##  Parts

- ESP32 DevKit V1
- DHT11 temperature sensor
- 2× 5161AS 7-segment displays
- 7× 1kΩ resistors
- 1× 4.7kΩ resistor
- Breadboard and jumper wires

##  Wiring

### DHT11 → ESP32

| DHT11 pin | ESP32 |
|---|---|
| VCC | 3V3 |
| DATA | GPIO 27 |
| NC | Not connected |
| GND | GND |

Connect a 4.7kΩ pull-up resistor between DATA and 3V3.

Full Detailed wiring -> [Wiring](wiring.md)

### 7-segment displays → ESP32

Both displays share the segment connections.

| Segment | Display pin | ESP32 GPIO |
|---|---:|---:|
| A | 7 | 13 |
| B | 6 | 14 |
| C | 4 | 16 |
| D | 2 | 17 |
| E | 1 | 18 |
| F | 9 | 19 |
| G | 10 | 21 |

Each shared segment line uses a 1kΩ resistor.

| Display | Common pins | ESP32 GPIO |
|---|---|---:|
| First | 3 + 8 | 25 |
| Second | 3 + 8 | 26 |

Decimal points are unused.

##  Getting started

1. Install [PlatformIO](https://platformio.org/).
2. Clone this repository:

   ```bash
   git clone https://github.com/ssh-ak74/esp32-digital-thermometer.git
   ```

3. Open the project in PlatformIO.
4. Build and upload to your ESP32.

##  Libraries

- DHT sensor library by Adafruit
- Adafruit Unified Sensor

##  How it works

The ESP32 reads the DHT11 and converts the temperature into two digits.

It rapidly switches between the two displays using multiplexing, making them appear to be lit simultaneously.

That's basically it.

---

**Built for fun. Debugged for hours.**

`BUILD • BREAK • REBUILD`

— AK74
