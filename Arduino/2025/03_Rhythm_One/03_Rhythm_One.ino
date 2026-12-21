const byte LED_PIN = 4;
void setup() { pinMode(LED_PIN, OUTPUT); }
void pulse() {
  digitalWrite(LED_PIN, HIGH);
  delay(100);
  digitalWrite(LED_PIN, LOW);
  delay(400);
}
void loop() {
  for (byte group = 0; group < 2; ++group) {
    for (byte note = 0; note < 3; ++note) pulse();
    delay(500);
  }
}
