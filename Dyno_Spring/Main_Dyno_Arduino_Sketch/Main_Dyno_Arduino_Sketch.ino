void setup() {
  Serial.begin(9600);
  pinMode(24, INPUT_PULLUP);
  pinMode(28, INPUT_PULLUP);
  pinMode(32, INPUT_PULLUP);
  pinMode(36, INPUT_PULLUP);
  pinMode(40, INPUT_PULLUP);
}

void loop() {
  Serial.print("KN3C: ");
  if (digitalRead(24) == LOW) {
    Serial.print("-1");
  } else if (digitalRead(28) == LOW) {
    Serial.print("+1");
  } else {
    Serial.print("0");
  }

  Serial.print("  S1: ");
  Serial.print(digitalRead(32) == LOW ? "ON" : "OFF");
  Serial.print("  S2: ");
  Serial.print(digitalRead(36) == LOW ? "ON" : "OFF");
  Serial.print("  S3: ");
  Serial.print(digitalRead(40) == LOW ? "ON" : "OFF");

  Serial.print("  Pot: ");
  Serial.println(analogRead(A15) / 1024.0);

  delay(100);
}