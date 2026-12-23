# ESP32 OLED Temperature & Uptime Display

An ESP32 Arduino sketch that displays simulated temperature readings and system uptime on a 128×64 SSD1306 I2C OLED screen, updated using non-blocking `millis()` timers. Designed for simulation in [Wokwi](https://wokwi.com/projects/483357264065400833) using the Adafruit SSD1306 and Adafruit GFX libraries.

## Features

- **128×64 I2C OLED output:** Drives an SSD1306 display over hardware I2C (`SDA` = GPIO 21, `SCL` = GPIO 22) at address `0x3C`.
- **Non-blocking dual timers:** Separates data sampling (`1000` ms) from screen refreshes (`500` ms) using `millis()` with no `delay()` calls.
- **Simulated temperature source:** Generates fluctuating readings from `24.00 °C` to `26.00 °C` (`25.00 ± 1.00 °C` in `0.01 °C` steps) so the display can be tested without an external sensor.
- **Live uptime counter:** Tracks elapsed runtime in whole seconds (`millis() / 1000`).
- **Startup splash message:** Briefly displays `"Hello, World!"` during `setup()` before the periodic readout takes over.

## Components

The Wokwi circuit in `diagram.json` includes the OLED display along with extra LEDs and a pushbutton wired on the board that are not used by this sketch.

| Part ID | Component | Details | Used by `sketch.ino`? |
| --- | --- | --- | --- |
| `esp` | ESP32 DevKitC V4 | `board-esp32-devkit-c-v4` | Yes |
| `oled1` | SSD1306 OLED Display | `board-ssd1306` (`i2cAddress: 0x3c`) | Yes |
| `led1` | Red LED | `wokwi-led` (`color: red`) | No |
| `r1` | 220 Ω Resistor | `wokwi-resistor` (series with `led1`) | No |
| `led2` | Green LED | `wokwi-led` (`color: green`) | No |
| `r2` | 220 Ω Resistor | `wokwi-resistor` (series with `led2`) | No |
| `btn1` | Green Pushbutton | `wokwi-pushbutton` (`color: green`, `xray: 1`) | No |

## Wiring

### Active Connections (Used by the Sketch)

| From | To | Purpose |
| --- | --- | --- |
| `esp:21` (GPIO 21) | `oled1:SDA` | I2C data line (`SDA`) |
| `esp:22` (GPIO 22) | `oled1:SCL` | I2C clock line (`SCL`) |
| `esp:3V3` | `oled1:VCC` | Display power (3.3 V) |
| `esp:GND.1` | `oled1:GND` | Display ground |
| `esp:TX` / `esp:RX` | `$serialMonitor:RX` / `$serialMonitor:TX` | Serial Monitor connection in Wokwi (initialized, no output sent) |

### Additional Connections in `diagram.json` (Unused by `sketch.ino`)

| From | To | Purpose |
| --- | --- | --- |
| `esp:26` (GPIO 26) | `r1:2` → `r1:1` → `led1:A`, `led1:C` → `esp:GND.2` | Red LED path |
| `esp:27` (GPIO 27) | `r2:2` → `r2:1` → `led2:A`, `led2:C` → `esp:GND.3` | Green LED path |
| `esp:14` (GPIO 14) | `btn1:1.l`, `btn1:2.l` → `esp:GND.2` | Pushbutton to ground |

## How It Works

1. The display object is declared as `Adafruit_SSD1306 oled(128, 64, &Wire, -1);` (128×64 pixels, hardware I2C via `&Wire`, no dedicated reset pin).
2. `setup()` initializes Serial at `115200` baud, starts I2C on GPIO 21 (`SDA`) and GPIO 22 (`SCL`), initializes the SSD1306 at `0x3C` using `SSD1306_SWITCHCAPVCC`, configures text size `1` in `SSD1306_WHITE`, and prints `"Hello, World!"` at `(0, 0)`.
3. Inside `loop()`, `millis()` drives two independent intervals:
   - **Every `1000` ms (`sampleInterval`):** Updates `temperature` to `25.0f + (random(-100, 101) / 100.0f)`. Because Arduino's `random(min, max)` upper bound is exclusive, `random(-100, 101)` returns integers from `-100` to `100`, producing values between `24.00` and `26.00` °C.
   - **Every `500` ms (`refreshInterval`):** Computes `uptime = now / 1000`, clears the buffer, moves the cursor to `(0, 0)`, prints the formatted temperature (two decimal places) and uptime in seconds, and pushes the buffer to the screen with `oled.display()`.

## Display Output

On boot (until the first `500` ms refresh):

```text
Hello, World!
```

On the first refresh (before the initial `1000` ms sample updates the default `25.0` value):

```text
Temperature: 25.00 C
Uptime: 0 s
```

Example reading during steady-state operation:

```text
Temperature: 25.42 C
Uptime: 12 s
```

## Getting Started

### Run in Wokwi

1. Open the saved project at [wokwi.com/projects/483357264065400833](https://wokwi.com/projects/483357264065400833) (or create a new ESP32 project and copy in `sketch.ino`, `diagram.json`, and `libraries.txt`).
2. Start the simulation to see `"Hello, World!"` followed by the live temperature and uptime display on the SSD1306 OLED.

### Run on Hardware (Arduino IDE)

1. Open `sketch.ino` in the Arduino IDE with ESP32 board support installed.
2. In the **Library Manager**, install **Adafruit SSD1306** and **Adafruit GFX Library** (and accept any dependency prompts).
3. Wire your 128×64 I2C SSD1306 OLED to GPIO 21 (`SDA`), GPIO 22 (`SCL`), `3V3`, and `GND` (the extra LEDs and pushbutton in `diagram.json` are not required).
4. Select your ESP32 board and serial port, then upload the sketch.

## Project Structure

```text
OLED_temperature_uptime_display/
├── sketch.ino          # ESP32 OLED temperature & uptime sketch
├── diagram.json        # Wokwi circuit parts and wiring
├── libraries.txt       # Required Wokwi libraries
└── wokwi-project.txt   # Wokwi project reference URL
```

## Customization

- **Sampling and refresh intervals:** Modify `sampleInterval` (`1000` ms) and `refreshInterval` (`500` ms) at the top of `sketch.ino`.
- **Real temperature sensor:** Replace `temperature = 25.0f + (random(-100, 101) / 100.0f);` with a reading from an actual sensor (for example, a DHT, DS18B20, BME280, or SHT31).
- **I2C pins or OLED address:** Change `Wire.begin(21, 22);` for alternate pins, or update `0x3C` in `oled.begin(...)` (and `i2cAddress` in `diagram.json`) if your module uses `0x3D`.
- **Display resolution:** Update the width and height arguments in `Adafruit_SSD1306 oled(128, 64, &Wire, -1);` for other SSD1306 sizes (such as 128×32).
- **Initialization check & random seed:** `oled.begin(...)`'s boolean return value is not checked, and `random()` is not seeded (so simulated readings typically follow the same sequence after each reset); add a failure check over Serial or a `randomSeed(...)` call if needed.
- **Using the extra hardware:** Wire behavior to the unused `led1` (GPIO 26), `led2` (GPIO 27), or `btn1` (GPIO 14) already placed in `diagram.json`—for example, high/low temperature indicator LEDs or a °C/°F toggle button.

## Dependencies

- **Built-in:** `Wire.h`
- **External (listed in `libraries.txt`):**
  - `Adafruit SSD1306`
  - `Adafruit GFX Library`
  - See [docs.wokwi.com/guides/libraries](https://docs.wokwi.com/guides/libraries) for Wokwi library configuration details.

## Author

- **Anonymous maker** (from `diagram.json`)