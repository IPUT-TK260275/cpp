// ボタンで点灯／消灯、つまみで4段階の調光
const byte LED_PIN = 4;
const byte BUTTON_PIN = 6;
const byte ROTARY_PIN = A0;
const byte INTERVAL = 5;  // ミリ秒

bool enabled = false;
bool previous = false;
byte phase = 0;
byte onSlots = 1;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
}

void loop() {
  const bool pressed = digitalRead(BUTTON_PIN);
  if (pressed && !previous) {
    enabled = !enabled;
    phase = 0;
  }
  previous = pressed;

  // 20msの周期ごとに点灯する区間数を決定（1〜4区間）。
  if (phase == 0) onSlots = 1 + analogRead(ROTARY_PIN) / 256;
  digitalWrite(LED_PIN, enabled && phase < onSlots);
  phase = (phase + 1) % 4;
  delay(INTERVAL);
}
