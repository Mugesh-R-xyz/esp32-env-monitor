// Day 2: analog sensors. Soil at two points and rain, all on ADC1.
// Prints raw counts plus a two-point percentage for each channel.

const int PIN_LDR    = 32;
const int PIN_SOIL_A = 33;
const int PIN_SOIL_B = 34;
const int PIN_RAIN   = 35;

// GPIO 32 reads 0 in every condition and is still unresolved, so the pin is
// set up but its value is not reported. See this folder's README and
// docs/calibration.md. Flip to true once the LDR or its wiring is sorted.
const bool REPORT_LDR = false;

// Two-point calibration from the readings measured on 24 Dec 2026.
// Soil falls when wet. Rain rises when wet. Different per sensor is normal.
const int SOIL_A_DRY = 4035;
const int SOIL_A_WET = 2705;
const int SOIL_B_DRY = 4095;
const int SOIL_B_WET = 2465;
const int RAIN_DRY   = 1550;
const int RAIN_WET   = 3950;

// Readings jitter by 20 to 40 counts, so each channel is averaged.
const int SAMPLES = 8;

int readAverage(int pin) {
  long total = 0;
  for (int i = 0; i < SAMPLES; i++) {
    total += analogRead(pin);
    delay(2);
  }
  return total / SAMPLES;
}

// How far the reading has moved from dry towards wet, as a percentage.
int wetPercent(int raw, int dry, int wet) {
  long pct = (long)(raw - dry) * 100 / (wet - dry);
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
  return pct;
}

void setup() {
  Serial.begin(115200);
  delay(300);
  pinMode(PIN_LDR, INPUT_PULLUP);
  pinMode(PIN_SOIL_A, INPUT);
  pinMode(PIN_SOIL_B, INPUT);
  pinMode(PIN_RAIN, INPUT);
  Serial.println("Day 2: analog sensors");
}

void loop() {
  int soilA = readAverage(PIN_SOIL_A);
  int soilB = readAverage(PIN_SOIL_B);
  int rain  = readAverage(PIN_RAIN);

  Serial.print("SOIL_A ");
  Serial.print(soilA);
  Serial.print(" (");
  Serial.print(wetPercent(soilA, SOIL_A_DRY, SOIL_A_WET));
  Serial.print("%)   SOIL_B ");
  Serial.print(soilB);
  Serial.print(" (");
  Serial.print(wetPercent(soilB, SOIL_B_DRY, SOIL_B_WET));
  Serial.print("%)   RAIN ");
  Serial.print(rain);
  Serial.print(" (");
  Serial.print(wetPercent(rain, RAIN_DRY, RAIN_WET));
  Serial.print("%)");

  if (REPORT_LDR) {
    Serial.print("   LDR ");
    Serial.print(readAverage(PIN_LDR));
  }

  Serial.println();
  delay(1000);
}
