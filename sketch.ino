#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);

float temperature = 25.0;
unsigned long lastSample = 0;
unsigned long lastRefresh = 0;
const unsigned long sampleInterval = 1000;
const unsigned long refreshInterval = 500;

void setup() {
    Serial.begin(115200);
    Wire.begin(21, 22);
    oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setTextColor(SSD1306_WHITE);
    oled.setCursor(0, 0);
    oled.println("Hello, World!");
    oled.display();
}

void loop() {
    unsigned long now = millis();
    if (now - lastSample >= sampleInterval) {
        temperature = 25.0f + (random(-100, 101) / 100.0f);
        lastSample = now;
    }
    if (now - lastRefresh >= refreshInterval) {
        unsigned long uptime = now / 1000;
        oled.clearDisplay();
        oled.setCursor(0, 0);
        oled.print("Temperature: ");
        oled.print(temperature, 2);
        oled.println(" C");
        oled.print("Uptime: ");
        oled.print(uptime);
        oled.println(" s");
        oled.display();
        lastRefresh = now;
    }
}