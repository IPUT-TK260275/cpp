// 5ms点灯、15ms消灯
const byte LED_PIN = 4;
const byte INTERVAL = 5;  // ミリ秒

byte phase = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, phase == 0);
  phase = (phase + 1) % 4;
  delay(INTERVAL);
}
