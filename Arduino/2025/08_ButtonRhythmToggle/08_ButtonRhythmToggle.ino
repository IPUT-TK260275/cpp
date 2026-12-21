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


const byte RHYTHM[] = {1, 1, 1, 0, 1, 1, 1, 0};
byte rhythmStep = 0;
unsigned long rhythmStartedAt = 0;
void startRhythm() {
  rhythmStep = 0;
  rhythmStartedAt = millis();
}
void updateRhythm() {
  const unsigned long now = millis();
  if (now - rhythmStartedAt >= 500) {
    rhythmStartedAt += 500;
    rhythmStep = (rhythmStep + 1) % sizeof(RHYTHM);
  }
  digitalWrite(LED_PIN, RHYTHM[rhythmStep] && now - rhythmStartedAt < 100 ? HIGH : LOW);
}

bool enabled = false;
void setup() { pinMode(LED_PIN, OUTPUT); pinMode(BUTTON_PIN, INPUT); }
void loop() {
  pollButton();
  if (shortPress) {
    enabled = !enabled;
    if (enabled) startRhythm();
    else digitalWrite(LED_PIN, LOW);
  }
  if (enabled) updateRhythm();
}
