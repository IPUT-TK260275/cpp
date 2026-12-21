#include <Wire.h>
#include <U8x8lib.h>
#include <DHT.h>
#include <Seeed_BMP280.h>
#include <LIS3DHTR.h>

U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);
DHT climate(DHT20);
BMP280 barometer;
LIS3DHTR<TwoWire> accelerometer;

void setup() {
    Serial.begin(115200);
    pinMode(4, OUTPUT);
    pinMode(6, INPUT);
    Wire.begin();
    oled.begin();
    oled.setPowerSave(0);
    oled.setFont(u8x8_font_chroma48medium8_r);
    oled.drawString(0, 0, "Grove Monitor");
    accelerometer.begin(Wire, 0x19);
    barometer.init();
    climate.begin();
}

void loop() {
    float values[2];
    climate.readTempAndHumidity(values);
    int knob = analogRead(A0);
    digitalWrite(4, digitalRead(6));
    if (digitalRead(6)) tone(5, map(knob, 0, 1023, 220, 880));
    else noTone(5);

    oled.setCursor(0, 2);
    oled.print(values[1], 1); oled.print(" C   ");
    oled.setCursor(0, 3);
    oled.print(values[0], 1); oled.print(" %   ");
    oled.setCursor(0, 4);
    oled.print(barometer.getPressure() / 100.0, 1); oled.print(" hPa  ");
    oled.setCursor(0, 6);
    oled.print("A0: "); oled.print(knob); oled.print("   ");

    Serial.print("Light:"); Serial.print(analogRead(A6));
    Serial.print(" Sound:"); Serial.println(analogRead(A2));
    Serial.print("X:"); Serial.print(accelerometer.getAccelerationX());
    Serial.print(" Y:"); Serial.print(accelerometer.getAccelerationY());
    Serial.print(" Z:"); Serial.println(accelerometer.getAccelerationZ());
    delay(150);
}
