// 切り替えるたびにつまみを読み、その値だけ待つ（0〜1023ms）
const byte LED_PIN = 4;
const byte ROTARY_PIN = A0;


void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(analogRead(ROTARY_PIN));
  digitalWrite(LED_PIN, LOW);
  delay(analogRead(ROTARY_PIN));
}
