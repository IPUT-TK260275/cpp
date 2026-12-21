const byte LED_PIN = 4;
const byte ROTARY_PIN = A0;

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

bool enabled = false;
byte phase = 0;
unsigned long lastTick = 0;
void setup() { pinMode(LED_PIN, OUTPUT); pinMode(BUTTON_PIN, INPUT); }
void loop() {
  pollButton();
  if (shortPress) {
    enabled = !enabled;
    phase = 0;
    lastTick = millis();
  }
  if (!enabled) {
    digitalWrite(LED_PIN, LOW);
    return;
  }
  const unsigned long now = millis();
  if (now - lastTick >= 5) {
    lastTick += 5;
    phase = (phase + 1) % 4;
  }
  const int rotary = analogRead(ROTARY_PIN);
  const byte onSlots = rotary < 256 ? 1 : rotary < 512 ? 2 : rotary < 768 ? 3 : 4;
  digitalWrite(LED_PIN, phase < onSlots ? HIGH : LOW);
}
