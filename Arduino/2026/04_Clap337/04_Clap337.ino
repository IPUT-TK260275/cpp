// Grove Beginner Kit のモジュールのPIN番号
#define PIN_LED 4

// Global 変数 (コード全体で使える変数)
unsigned long cntLoop  = 0;   // loop関数を実行した回数を保持する．

void setup() {
  // プログラムの開始時に1度だけ実行される関数．
  Serial.begin(9600);          // シリアル通信を開始する．
  Serial.print("setup()\n");   // 印字する．
  pinMode(PIN_LED, OUTPUT);
}

void loop() {
  // setup関数の実行終了後に何度も繰り返し実行される関数．
  Serial.print(cntLoop); Serial.print("\n");
  // 4、8、16拍目は休符。1拍は500ミリ秒。
  for (byte beat = 1; beat <= 16; ++beat) {
    if (beat == 4 || beat == 8 || beat == 16) {
      delay(500);
    } else {
      digitalWrite(PIN_LED, HIGH);
      delay(100);
      digitalWrite(PIN_LED, LOW);
      delay(400);
    }
  }
  ++cntLoop;
}
