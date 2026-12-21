// 押すたびに消灯 → 点灯 → 点滅 → 消灯
const byte LED_PIN = 4;
const byte BUTTON_PIN = 6;
const byte INTERVAL = 20;  // ミリ秒

bool previous = false;
const byte OFF = 0, ON = 1, BLINK = 2;
byte mode = OFF;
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
    mode = (mode + 1) % 3;
    tick = 0;
  }
  digitalWrite(LED_PIN, mode == ON || (mode == BLINK && tick < 5));
  tick = (tick + 1) % 25;
  delay(INTERVAL);
}
