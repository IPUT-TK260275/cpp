const byte LED_PIN = 4;

const byte BUTTON_PIN = 6;
bool rawButton = LOW;
bool stableButton = LOW;
unsigned long buttonChangedAt = 0;
unsigned long buttonPressedAt = 0;
bool longReported = false;
bool shortPress = false;
bool longPress = false;

void pollButton() {
  shortPress = false;
  longPress = false;
  const bool raw = digitalRead(BUTTON_PIN);
  const unsigned long now = millis();
  if (raw != rawButton) {
    rawButton = raw;
    buttonChangedAt = now;
  }
  if (now - buttonChangedAt >= 25 && raw != stableButton) {
    stableButton = raw;
    if (stableButton) {
      buttonPressedAt = now;
      longReported = false;
    } else if (!longReported) {
      shortPress = true;
    }
  }
  if (stableButton && !longReported && now - buttonPressedAt >= 1000) {
    longPress = true;
    longReported = true;
  }
}


bool blinkOn = false;
unsigned long blinkChangedAt = 0;
void startBlink() {
  blinkOn = true;
  blinkChangedAt = millis();
  digitalWrite(LED_PIN, HIGH);
}
void updateBlink() {
  const unsigned long now = millis();
  if (now - blinkChangedAt >= (blinkOn ? 100UL : 400UL)) {
    blinkOn = !blinkOn;
    blinkChangedAt = now;
    digitalWrite(LED_PIN, blinkOn ? HIGH : LOW);
  }
}

byte mode = 0; // 0: off, 1: on, 2: blinking
void setup() { pinMode(LED_PIN, OUTPUT); pinMode(BUTTON_PIN, INPUT); }
void loop() {
  pollButton();
  if (longPress) mode = mode == 0 ? 1 : 0;
  if (shortPress && mode != 0) {
    mode = mode == 1 ? 2 : 1;
    if (mode == 2) startBlink();
  }
  if (mode == 2) updateBlink();
  else digitalWrite(LED_PIN, mode == 1 ? HIGH : LOW);
}
