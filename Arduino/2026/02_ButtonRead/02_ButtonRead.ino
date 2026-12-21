// Grove Beginner Kit のモジュールのPIN番号
#define PIN_LED 4
#define PIN_BUTTON 6

// Global 変数 (コード全体で使える変数)
unsigned long cntLoop = 0;   // loop関数を実行した回数を保持するカウンタ．

void setup() {
  Serial.begin(9600);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUTTON, INPUT);
}

void loop() {
  Serial.print("["); Serial.print(cntLoop); Serial.print("]\n"); // cntLoop を印字
  int valueButton = digitalRead(PIN_BUTTON);     // ボタンの電圧を取得 (0: LOW, 1: HIGH)
  Serial.print(valueButton); Serial.print("\n"); // valueButton を印字
  if (cntLoop % 2 == 0) { digitalWrite(PIN_LED, HIGH); } // cntLoop が偶数のときは点灯
  else { digitalWrite(PIN_LED, LOW); }                   // cntLoop が奇数のときは消灯
  delay(500);
  cntLoop = cntLoop + 1;
}
