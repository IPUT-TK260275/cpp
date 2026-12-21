// 長押しで電源切替、点灯中と点滅中は短押しで相互に切替
const byte LED_PIN = 4;
const byte BUTTON_PIN = 6;
const byte INTERVAL = 20;  // ミリ秒

const byte OFF = 0, ON = 1, BLINK = 2;
byte mode = OFF;
byte tick = 0;
bool previous = false;
unsigned long pressedAt = 0;
bool longHandled = false;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
}

void loop() {
  const bool pressed = digitalRead(BUTTON_PIN);
  const unsigned long now = millis();
  if (pressed && !previous) {
    pressedAt = now;
    longHandled = false;
  }
  // 1秒に達したら一度だけ処理。ちょうど離した回も判定に含める。
  if (previous && !longHandled && now - pressedAt >= 1000) {
    longHandled = true;
    mode = (mode == OFF) ? ON : OFF;
    tick = 0;
  } else if (previous && !pressed && !longHandled && mode != OFF) {
    mode = (mode == ON) ? BLINK : ON;
    tick = 0;
  }
  previous = pressed;
  digitalWrite(LED_PIN, mode == ON || (mode == BLINK && tick < 5));
  tick = (tick + 1) % 25;
  delay(INTERVAL);
}
