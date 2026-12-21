const byte LIGHT_PIN = A6;
unsigned long lastSample = 0;
void setup() { Serial.begin(9600); }
void loop() {
  if (millis() - lastSample < 20) return;
  lastSample = millis();
  Serial.println(analogRead(LIGHT_PIN));
}
