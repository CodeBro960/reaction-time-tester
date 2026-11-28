const int BUTTON_PIN = 2;
const int LED_PIN = 8;
const int BUZZER_PIN = 9; // Leave Pin 9 empty if testing LED only

unsigned long bestTime = 999999;
unsigned long totalTime = 0;
int validTrials = 0;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);
  randomSeed(analogRead(A0)); // Floating A0 noise seeds random delays

  Serial.println("=== Reaction-Time Tester ===");
  Serial.println("Wait for the LED/beep, then press the button immediately!");
  Serial.println("--------------------------------------------------------");
}

void loop() {
  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);

  // Wait until button is released before starting next round
  while (digitalRead(BUTTON_PIN) == LOW) {
    delay(10);
  }

  Serial.println("\nGet ready...");
  unsigned long waitDuration = random(2000, 5000); // Random 2 to 5 sec delay
  unsigned long waitStart = millis();

  // Monitor for premature presses during the countdown
  while (millis() - waitStart < waitDuration) {
    if (digitalRead(BUTTON_PIN) == LOW) {
      Serial.println("FALSE START! You pressed before the signal.");
      tone(BUZZER_PIN, 200, 300);
      delay(1000);
      return; // Abort and restart round
    }
  }

  // Trigger stimulus and capture exact start timestamp
  digitalWrite(LED_PIN, HIGH);
  tone(BUZZER_PIN, 1000, 100);
  unsigned long cueTime = millis();

  // Tight polling loop for millisecond accuracy
  while (digitalRead(BUTTON_PIN) == HIGH) {
  }

  unsigned long reactionTime = millis() - cueTime;
  digitalWrite(LED_PIN, LOW);

  validTrials++;
  totalTime += reactionTime;
  if (reactionTime < bestTime) {
    bestTime = reactionTime;
  }

  Serial.print("Trial #");
  Serial.print(validTrials);
  Serial.print(" | Reaction Time: ");
  Serial.print(reactionTime);
  Serial.print(" ms | Best: ");
  Serial.print(bestTime);
  Serial.print(" ms | Avg: ");
  Serial.print(totalTime / validTrials);
  Serial.println(" ms");

  delay(1200);
}
