const byte LED_PIN = 4;
const byte ROTARY_PIN = A0;
bool on = false;
unsigned long changedAt = 0;
void setup() { pinMode(LED_PIN, OUTPUT); }
void loop() {
  // Map 0..1023 to 100..1123 ms so both states remain visible.
  const unsigned long period = 100UL + analogRead(ROTARY_PIN);
  const unsigned long now = millis();
  if (now - changedAt >= period) {
    changedAt = now;
    on = !on;
    digitalWrite(LED_PIN, on ? HIGH : LOW);
  }
}
