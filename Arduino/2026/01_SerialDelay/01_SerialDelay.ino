unsigned long cntLoop = 0;

void setup() {
  Serial.begin(9600);
  Serial.print("setup()\n");
}

void loop() {
  Serial.print(cntLoop);
  Serial.print("\n");
  delay(1000);
  cntLoop = cntLoop + 1;
}
