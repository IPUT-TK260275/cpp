#include <Wire.h>
#include <U8x8lib.h>
#include <DHT.h>
#include <Seeed_BMP280.h>
#include <LIS3DHTR.h>
#include <SPL07-003.h>

U8X8_SSD1306_128X64_NONAME_HW_I2C screen(U8X8_PIN_NONE);
DHT climate(DHT20);
DHT legacy(3, DHT11);
BMP280 bmp;
SPL07_003 spl;
LIS3DHTR<TwoWire> lis;

void setup() {
    Serial.begin(115200);
    Wire.begin();
    screen.begin();
    screen.setPowerSave(0);
    screen.setFont(u8x8_font_chroma48medium8_r);
    screen.drawString(0, 0, "Grove");
    measure();
}

// Intentionally declared after setup to exercise Arduino prototype generation.
void measure() {
    lis.begin(Wire, 0x19);
    if (lis) {
        Serial.print("xyz ");
        Serial.print(lis.getAccelerationX()); Serial.print(' ');
        Serial.print(lis.getAccelerationY()); Serial.print(' ');
        Serial.println(lis.getAccelerationZ());
    }
    if (bmp.init()) {
        Serial.print("bmp ");
        Serial.print(bmp.getTemperature()); Serial.print(' ');
        Serial.println(bmp.getPressure());
    }
    if (spl.begin()) {
        Serial.print("spl ");
        Serial.print(spl.readTemperature()); Serial.print(' ');
        Serial.println(spl.readPressure());
    }
    climate.begin();
    float values[2];
    climate.readTempAndHumidity(values);
    Serial.print("dht20 ");
    Serial.print(values[1]); Serial.print(' ');
    Serial.println(values[0]);
    legacy.begin();
    Serial.print("dht11 ");
    Serial.print(legacy.readTemperature()); Serial.print(' ');
    Serial.println(legacy.readHumidity());
}

void loop() {}
