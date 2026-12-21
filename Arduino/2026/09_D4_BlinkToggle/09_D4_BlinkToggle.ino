// 押すたびに点滅／消灯（100ms点灯、400ms消灯）
const byte LED_PIN = 4;
const byte BUTTON_PIN = 6;
const byte INTERVAL = 20;  // ミリ秒

bool previous = false;
bool enabled = false;
byte tick = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
}

void loop() {
  const bool pressed = digitalRead(BUTTON_PIN);
  const bool pushed = pressed && !previous;
  previous = pressed;
  if (pushed) {
    enabled = !enabled;
    tick = 0;
  }
  digitalWrite(LED_PIN, enabled && tick < 5);
  tick = (tick + 1) % 25;
  delay(INTERVAL);
}
