const int PIN_GREEN = 25;
const int PIN_RED   = 26;
const int PIN_BUZZ  = 27;

void setup() {
  Serial.begin(115200);
  delay(300);
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_BUZZ, OUTPUT);
  digitalWrite(PIN_GREEN, LOW);
  digitalWrite(PIN_RED, LOW);
  Serial.println("Day 1: LEDs and buzzer");
}

void loop() {
  Serial.println("NORMAL");
  digitalWrite(PIN_GREEN, HIGH);
  digitalWrite(PIN_RED, LOW);
  delay(2000);

  Serial.println("WARNING");
  digitalWrite(PIN_GREEN, LOW);
  digitalWrite(PIN_RED, HIGH);
  delay(2000);

  Serial.println("FAULT");
  tone(PIN_BUZZ, 2000, 500);
  delay(500);
  digitalWrite(PIN_RED, LOW);
  delay(1500);
}
