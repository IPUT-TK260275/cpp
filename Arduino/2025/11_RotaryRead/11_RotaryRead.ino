const byte ROTARY_PIN = A0;
unsigned long lastSample = 0;
void setup() { Serial.begin(9600); }
void loop() {
  if (millis() - lastSample < 20) return;
  lastSample = millis();
  Serial.println(analogRead(ROTARY_PIN));
}
