const byte LED_PIN = 4;
const byte BUTTON_PIN = 6;
unsigned long lastSample = 0;
void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
}
void loop() {
  const unsigned long now = millis();
  if (now - lastSample < 20) return;
  lastSample = now;
  const bool pressed = digitalRead(BUTTON_PIN);
  digitalWrite(LED_PIN, pressed ? HIGH : LOW);
  Serial.println(pressed);
}
