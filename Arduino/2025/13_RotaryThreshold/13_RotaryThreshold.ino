const byte LED_PIN = 4;
const byte ROTARY_PIN = A0;
void setup() { pinMode(LED_PIN, OUTPUT); }
void loop() {
  digitalWrite(LED_PIN, analogRead(ROTARY_PIN) < 512 ? HIGH : LOW);
}
