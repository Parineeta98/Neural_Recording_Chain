#include "codes.h"

const int PWM_PIN = 5;           // signal out
const int SYNC_PIN = 6;          // start pulse to the S3
const uint32_t SAMPLE_US = 50;   // 20,000 samples per second

void setup() {
  Serial.begin(115200);
  disableCore0WDT();             // the playback loop never rests, so switch off the watchdog
  pinMode(SYNC_PIN, OUTPUT);
  digitalWrite(SYNC_PIN, LOW);
  ledcAttach(PWM_PIN, 312500, 8);
  ledcWrite(PWM_PIN, 128);       // the middle: about 1.65 V
  delay(3000);                   // time to get everything else ready
}

void loop() {
  digitalWrite(SYNC_PIN, HIGH);  // start pulse: sample 0 begins now
  uint32_t next_time = micros();

  for (int i = 0; i < N_CODES; i++) {
    // wait for the next 50 us slot
    while ((int32_t)(micros() - next_time) < 0) {
    }
    next_time = next_time + SAMPLE_US;

    ledcWrite(PWM_PIN, codes[i]);

    if (i == 20) {
      digitalWrite(SYNC_PIN, LOW);   // the pulse lasts 20 samples = 1 ms
    }
  }

  ledcWrite(PWM_PIN, 128);
  Serial.println("playback done");
  delay(5000);                   // pause, then play again
}