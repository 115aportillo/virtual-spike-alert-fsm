// Pin definitions
const int SENSOR_PIN = A0;     // Potentiometer (fake EEG signal)
const int GREEN_LED  = 8;      // Normal status
const int RED_LED    = 9;      // Alert status

// Threshold & debounce settings
const int THRESHOLD       = 700; // Out of 0..1023 (~3.4V on a 5V board)
const int REQUIRED_COUNT  = 3;   // Must stay high 3 samples in a row
const int SAMPLE_DELAY_MS = 250; // 4 Hz polling for live Serial output

// State variables
int highCount = 0;
bool alarmActive = false;

void setup() {
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  Serial.begin(9600);
  Serial.println("Spike-Alert Monitor Started");
  Serial.println("time_ms,sensor_value,high_count,state");
}

void loop() {
  int value = analogRead(SENSOR_PIN);

  // Check if reading crossed the threshold
  if (value >= THRESHOLD) {
    highCount++;
  } else {
    highCount = 0; // Reset immediately on a normal reading (filters 1-sample glitches)
  }

  // Update alarm state
  if (highCount >= REQUIRED_COUNT) {
    alarmActive = true;
  } else {
    alarmActive = false;
  }

  // Drive LEDs
  if (alarmActive) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
  } else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
  }

  // Log CSV-style line to Serial Monitor
  Serial.print(millis());
  Serial.print(",");
  Serial.print(value);
  Serial.print(",");
  Serial.print(highCount);
  Serial.print(",");
  Serial.println(alarmActive ? "ALERT" : "NORMAL");

  delay(SAMPLE_DELAY_MS);
}
