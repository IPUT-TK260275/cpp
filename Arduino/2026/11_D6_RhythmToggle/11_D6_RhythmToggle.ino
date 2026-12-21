// 押すたびに三・三・七拍子を開始／停止
const byte LED_PIN = 4;
const byte BUTTON_PIN = 6;
const byte INTERVAL = 20;  // ミリ秒

bool previous = false;
bool enabled = false;
// 1拍 = 25回 × 20ms。最初の5回だけ点灯し、休符では点灯しない。
const byte beats[] = {1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0};
unsigned int tick = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
}

void loop() {
  const bool pressed = digitalRead(BUTTON_PIN);
  const bool pushed = pressed && !previous;
  previous = pressed;
  if (pushed) enabled = !enabled;
  if (enabled) {
    const bool on = beats[tick / 25] && tick % 25 < 5;
    digitalWrite(LED_PIN, on);
    tick = (tick + 1) % 400;
  } else {
    digitalWrite(LED_PIN, LOW);
    tick = 0;
  }
  delay(INTERVAL);
}
