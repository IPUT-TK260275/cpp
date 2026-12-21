#include <Arduino.h>
#include <EEPROM.h>
#include <Wire.h>
#include <SPI.h>
#include <SoftwareSerial.h>

static_assert(sizeof(int) == 2 && sizeof(long) == 4, "AVR types");
static_assert(LED_BUILTIN == 13 && digitalPinToInterrupt(2) == 0, "Uno pins");
volatile bool triggered = false;
void rising() { triggered = true; }

void setup() {
    Serial.begin(115200);
    pinMode(4, OUTPUT);
    pinMode(6, INPUT);
    pinMode(7, INPUT_PULLUP);
    pinMode(LED_BUILTIN, OUTPUT);
    attachInterrupt(digitalPinToInterrupt(2), rising, RISING);
    byte flags = 0;
    bitSet(flags, 7);
    Serial.print(F("flags="));
    Serial.println(flags, HEX);
    String label = "arduino";
    label.toUpperCase();
    Serial.println(label + String(bitRead(flags, 7)));
    EEPROM.update(1, 42);
    Serial.println(EEPROM.read(1));
    tone(5, 440, 200);
}

void loop() {
    digitalWrite(4, digitalRead(6));
    digitalWrite(LED_BUILTIN, triggered && digitalRead(7));
    if (Serial.available()) {
        String line = Serial.readStringUntil('\n');
        Serial.print(line);
        Serial.print(':');
        Serial.print(analogRead(A6));
        Serial.print(',');
        Serial.print(analogRead(A2));
        Serial.print(',');
        Serial.println(constrain(map(analogRead(A0), 0, 1023, 0, 255), 0, 255));
    }
    delay(5);
}
