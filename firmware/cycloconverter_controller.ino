// Transcribed from the Arduino code listing in the project report (PDF, pp. 6-7).
// This is an unverified example, not production-ready or safety-certified firmware.

const int zeroCrossPin = 2;   // Zero-cross detection input
const int scrPos = 8;         // SCR gate for positive half-cycle
const int scrNeg = 9;         // SCR gate for negative half-cycle

volatile int zcCount = 0;
volatile bool triggerNow = false;

void setup() {
  pinMode(zeroCrossPin, INPUT);
  pinMode(scrPos, OUTPUT);
  pinMode(scrNeg, OUTPUT);
  digitalWrite(scrPos, LOW);
  digitalWrite(scrNeg, LOW);

  attachInterrupt(digitalPinToInterrupt(zeroCrossPin), zeroCrossISR, RISING);
}

void loop() {
  if (triggerNow) {
    triggerNow = false;

    if (zcCount % 4 == 0) {
      fireGate(scrPos);  // Fire positive SCR
    }
    else if (zcCount % 4 == 2) {
      fireGate(scrNeg);  // Fire negative SCR
    }
  }
}

void zeroCrossISR() {
  zcCount++;
  triggerNow = true;
}

void fireGate(int pin) {
  digitalWrite(pin, HIGH);
  delay(2);               // Gate pulse duration: 2-5 ms
  digitalWrite(pin, LOW);
}
