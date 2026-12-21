// 照度センサの値をシリアルモニタに表示
const byte LIGHT_PIN = A6;
const byte INTERVAL = 20;  // ミリ秒

unsigned long cntLoop = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  Serial.print("[");
  Serial.print(cntLoop++);
  Serial.print("] ");
  Serial.println(analogRead(LIGHT_PIN));
  delay(INTERVAL);
}
