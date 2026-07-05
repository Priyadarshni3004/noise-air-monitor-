/********************************************
  Noise + Air Pollution Monitor (NO LCD)
  Output: Serial Monitor + LED Alerts + Buzzer
********************************************/

// Pins
const int soundPin = A0;   // Sound sensor
const int airPin   = A1;   // MQ-135 sensor

const int greenLED = 4;
const int yellowLED = 5;
const int redLED = 6;
const int buzzer = 3;      // Your buzzer pin

// Thresholds
float safeNoise = 60;   // dB
float medNoise  = 85;   // dB

int safeAir  = 200;     // MQ-135 approx
int medAir   = 400;

// Convert analog reading to approximate dB
float convertToDB(int analogValue) {
  float voltage = analogValue * (5.0 / 1023.0);
  float dB = voltage * 50.0 + 30;  // Approx calibration
  return dB;
}

void setup() {
  Serial.begin(9600);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Serial.println("Noise + Air Quality Monitor Started");
}

void loop() {

  // Read sensor values
  int soundRaw = analogRead(soundPin);
  int airRaw   = analogRead(airPin);

  float noiseDB = convertToDB(soundRaw);
  int airLevel = map(airRaw, 0, 1023, 0, 1000); // Approx AQ index

  // Print to Serial Monitor
  Serial.print("Noise(dB): ");
  Serial.print(noiseDB);
  Serial.print(" | Air AQI: ");
  Serial.print(airLevel);

  // Combined health score just for reference
  float combined = (noiseDB / 120.0 * 100 + airLevel / 1000.0 * 100) / 2;
  Serial.print(" | Combined Risk: ");
  Serial.println(combined);

  // Reset LEDs + buzzer
  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, LOW);
  noTone(buzzer);

  // Condition checks
  if (noiseDB < safeNoise && airLevel < safeAir) {
    // Safe
    digitalWrite(greenLED, HIGH);

  } else if (noiseDB < medNoise && airLevel < medAir) {
    // Moderate
    digitalWrite(yellowLED, HIGH);
    tone(buzzer, 1000, 150); // short beep

  } else {
    // Dangerous
    digitalWrite(redLED, HIGH);
    tone(buzzer, 2000, 500); // long beep
  }

  delay(700);
}
