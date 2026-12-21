#define INTERVAL 20   // loop関数のインターバルは20ミリ秒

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

// インターバル付loop関数．関数ボディの最後のdelay以外のところではdelayを使わない。
// 時間の管理はcntLoopを用いて行う．
// cntLoopが1増えるのに(loop関数を1回実行し終えるのに)かかる時間は20ミリ秒。
void loop() {
  Serial.print("["); Serial.print(cntLoop); Serial.print("] "); // cntLoop を印字
  int valueButton = digitalRead(PIN_BUTTON);     // ボタンの電圧を取得 (0: LOW, 1: HIGH)
  Serial.print(valueButton); Serial.print("\n"); // valueButton を印字
  if (cntLoop % 50 < 25) { digitalWrite(PIN_LED, HIGH); } // 0-500ミリ秒 は点灯
  else { digitalWrite(PIN_LED, LOW); }                    // 500-1000ミリ秒 は消灯
  cntLoop = cntLoop + 1;
  delay(INTERVAL);   // loop関数のインターバル
}
