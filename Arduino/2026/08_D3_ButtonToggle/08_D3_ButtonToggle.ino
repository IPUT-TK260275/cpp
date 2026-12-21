// 押すたびに点灯／消灯
const byte LED_PIN = 4;
const byte BUTTON_PIN = 6;
const byte INTERVAL = 20;  // ミリ秒

bool previous = false;
bool enabled = false;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
}

void loop() {
  const bool pressed = digitalRead(BUTTON_PIN);
  const bool pushed = pressed && !previous;
  previous = pressed;
  if (pushed) enabled = !enabled;
  digitalWrite(LED_PIN, enabled);
  delay(INTERVAL);
}
