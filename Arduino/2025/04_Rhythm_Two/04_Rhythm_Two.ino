const byte LED_PIN = 4;
const byte NOTES_PER_GROUP[] = {3, 3, 4, 3};
void setup() { pinMode(LED_PIN, OUTPUT); }
void pulse() {
  digitalWrite(LED_PIN, HIGH);
  delay(100);
  digitalWrite(LED_PIN, LOW);
  delay(400);
}
void loop() {
  for (byte group = 0; group < 4; ++group) {
    for (byte note = 0; note < NOTES_PER_GROUP[group]; ++note) pulse();
    if (NOTES_PER_GROUP[group] == 3) delay(500);
  }
}
