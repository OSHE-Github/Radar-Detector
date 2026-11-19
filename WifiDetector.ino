#define STARTUP_ENABLED 1
#define SERIAL_ENABLED 0

const int detectorPin = A0;
const int buzzerPin = 9;

// Meter output pins
const int meterPins[4] = {2, 3, 4, 5};

// ADC settings
const float ADC_REF = 5.0;
const int ADC_MAX = 1023;

// Sampling settings
const unsigned long SAMPLE_WINDOW_US = 20000;

// Startup calibration
const unsigned long CALIBRATION_TIME_MS = 5000;
float baselineVoltage = 0.0;

// Running average
const float alpha = 0.20;
float averageVoltage = 0.0;

// Peak hold settings
const unsigned long HOLD_TIME_MS = 500;

byte displayedLevel = 0;
unsigned long lastHoldTime = 0;

// --------------------------------------------------
// METER VOLTAGE THRESHOLDS
// Lower voltage = higher meter state
// --------------------------------------------------

const float thresholds[9] = {
  1.60,  // State 1
  1.56,  // State 2
  1.51,  // State 3
  1.45,  // State 4
  1.39,  // State 5
  1.29,  // State 6
  1.16,  // State 7
  1.00,  // State 8
  0.80   // State 9
};

// --------------------------------------------------
// METER OUTPUT COMBINATIONS
// Bits correspond to D5 D4 D3 D2
// --------------------------------------------------

const byte meterStates[10] = {
  0b0000,  // State 0: None
  0b0010,  // State 1: D3
  0b0101,  // State 2: D2, D4
  0b0011,  // State 3: D2, D3
  0b0111,  // State 4: D2, D3, D4
  0b1000,  // State 5: D5
  0b1001,  // State 6: D2, D5
  0b1010,  // State 7: D3, D5
  0b1011,  // State 8: D2, D3, D5
  0b1111   // State 9: All HIGH
};

// Buzzer settings
const float BUZZER_ON_V = 1.10;
const float BUZZER_OFF_V = 1.20;
bool buzzerActive = false;

// --------------------------------------------------
// SAMPLE MINIMUM VOLTAGE OVER 20 ms
// --------------------------------------------------

float sampleVoltage() {

  int minADC = 1023;
  unsigned long startTime = micros();

  while (micros() - startTime < SAMPLE_WINDOW_US) {

    int adc = analogRead(detectorPin);

    if (adc < minADC) {
      minADC = adc;
    }
  }

  return minADC * ADC_REF / ADC_MAX;
}

// --------------------------------------------------
// DETERMINE METER STATE
// --------------------------------------------------

byte getMeterLevel(float voltage) {

  byte level = 0;

  for (int i = 0; i < 9; i++) {
    if (voltage <= thresholds[i]) {
      level = i + 1;
    }
  }

  return level;
}

// --------------------------------------------------
// UPDATE METER PINS
// SAME METHOD AS YOUR WORKING CODE
// --------------------------------------------------

void updateMeter(byte level) {

  byte outputState = meterStates[level];

  for (int i = 0; i < 4; i++) {

    bool pinState = bitRead(outputState, i);

    digitalWrite(meterPins[i], pinState);
  }
}

// --------------------------------------------------
// UPDATE BUZZER
// --------------------------------------------------

void updateBuzzer(float voltage) {

  if (!buzzerActive && voltage <= BUZZER_ON_V) {
    buzzerActive = true;
    tone(buzzerPin, 2093 /* C7 */);
  }

  if (buzzerActive && voltage >= BUZZER_OFF_V) {
    buzzerActive = false;
    noTone(buzzerPin);
  }
}

// --------------------------------------------------
// SETUP
// --------------------------------------------------

void setup() {

  pinMode(buzzerPin, OUTPUT);
  noTone(buzzerPin);

  for (int i = 0; i < 4; i++) {
    pinMode(meterPins[i], OUTPUT);
    digitalWrite(meterPins[i], LOW);
  }

#if STARTUP_ENABLED
  updateMeter(0b1111);
  tone(buzzerPin, 220 /* A3 */);
  delay(150);
  tone(buzzerPin, 523 /* C5 */, 150);
  
  // 5-second startup calibration
#if SERIAL_ENABLED
  Serial.begin(500000);
  Serial.println("Calibrating room RF level...");
#endif

  unsigned long startTime = millis();
  unsigned long sampleCount = 0;
  double voltageSum = 0.0;

  while (millis() - startTime < CALIBRATION_TIME_MS) {

    float voltage = sampleVoltage();

    voltageSum += voltage;
    sampleCount++;
  }

  updateMeter(0b0000);

  baselineVoltage = voltageSum / sampleCount;
  averageVoltage = baselineVoltage;

#if SERIAL_ENABLED
  Serial.print("Room baseline: ");
  Serial.print(baselineVoltage, 3);
  Serial.println(" V");
#endif
#endif

  // Initialize hold timer
  displayedLevel = 0;
  lastHoldTime = millis();

#if SERIAL_ENABLED
  Serial.println("Wi-Fi detector running...");
#endif
}

// --------------------------------------------------
// MAIN LOOP
// --------------------------------------------------

void loop() {

  // Sample AD8317 output
  float minVoltage = sampleVoltage();

  // Running average
  averageVoltage =
      alpha * minVoltage +
      (1.0 - alpha) * averageVoltage;

  // Determine current detected state
  byte meterLevel = getMeterLevel(averageVoltage);

  unsigned long now = millis();

  // ----------------------------------------------
  // 0.5 SECOND PEAK HOLD
  // ----------------------------------------------

  // Immediately jump to higher detected state
  if (meterLevel > displayedLevel) {

    displayedLevel = meterLevel;
    lastHoldTime = now;
  }

  // Same state detected: reset hold timer
  else if (meterLevel == displayedLevel) {

    lastHoldTime = now;
  }

  // Lower state: decrease by one after 0.5 seconds
  else if (displayedLevel > 0 &&
           now - lastHoldTime >= HOLD_TIME_MS) {

    displayedLevel--;
    lastHoldTime = now;
  }

  // ----------------------------------------------
  // OUTPUT DIGITAL PINS
  // SAME AS WORKING CODE
  // ----------------------------------------------

  updateMeter(displayedLevel);

  // Update buzzer based on live voltage
  updateBuzzer(averageVoltage);

#if SERIAL_ENABLED
  // Serial output
  Serial.print("Baseline: ");
  Serial.print(baselineVoltage, 3);

  Serial.print(" V  Min: ");
  Serial.print(minVoltage, 3);

  Serial.print(" V  Avg: ");
  Serial.print(averageVoltage, 3);

  Serial.print(" V  Detected: ");
  Serial.print(meterLevel);

  Serial.print("  Displayed: ");
  Serial.print(displayedLevel);

  Serial.print("  Buzzer: ");
  Serial.println(buzzerActive ? "ON" : "OFF");
#endif
}
