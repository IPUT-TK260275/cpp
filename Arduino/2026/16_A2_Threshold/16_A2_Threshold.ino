// つまみの値が512未満なら点灯
const byte LED_PIN = 4;
const byte ROTARY_PIN = A0;
const byte INTERVAL = 20;  // ミリ秒


void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, analogRead(ROTARY_PIN) < 512);
  delay(INTERVAL);
}
