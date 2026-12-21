// 三・三・七拍子
const byte LED_PIN = 4;
const byte INTERVAL = 20;  // ミリ秒

// 1拍 = 25回 × 20ms。最初の5回だけ点灯し、休符では点灯しない。
const byte beats[] = {1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0};
unsigned int tick = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  const bool on = beats[tick / 25] && tick % 25 < 5;
  digitalWrite(LED_PIN, on);
  tick = (tick + 1) % 400;
  delay(INTERVAL);
}
