// Day 3: MPU6050 over I2C. Tilt from the accelerometer, vibration from how
// far the total acceleration sits from 1 g, rotation rate from the gyroscope.
//
// The gyroscope does not read zero when the board is still. Every cheap
// MPU6050 carries a fixed offset on each axis, so this sketch measures that
// offset at startup with the board sitting still, prints it, and subtracts it
// from every reading after that. Without the subtraction, any vibration check
// built on the gyroscope fires on a board that is not moving.

#include <Wire.h>

const int PIN_SDA = 21;
const int PIN_SCL = 22;
const int MPU_ADDR = 0x68;

// Registers, from the MPU6050 register map.
const byte REG_WHO_AM_I = 0x75;
const byte REG_PWR_MGMT_1 = 0x6B;
const byte REG_ACCEL_CONFIG = 0x1C;
const byte REG_GYRO_CONFIG = 0x1B;
const byte REG_ACCEL_XOUT_H = 0x3B;

// The accelerometer range set in setup(), used to turn raw counts into g.
// The gyroscope range is +/- 250 deg/s, which is 131 counts per deg/s; the
// sketch keeps the gyro figures in raw counts so they line up with the
// resting and shake numbers recorded in docs/calibration.md.
const float ACCEL_COUNTS_PER_G = 16384.0;

// The offset is averaged over this many samples, which takes about a second.
// The board has to be still for the whole of it.
const int BIAS_SAMPLES = 200;

float gyroBiasX = 0;
float gyroBiasY = 0;
float gyroBiasZ = 0;

void writeReg(byte reg, byte value) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission(true);
}

byte readReg(byte reg) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 1, true);
  return Wire.available() ? Wire.read() : 0;
}

int16_t readInt16() {
  int16_t high = Wire.read();
  int16_t low = Wire.read();
  return (high << 8) | low;
}

// One burst, so the accelerometer and the gyroscope come from the same sample.
bool readAxes(int16_t accel[3], int16_t gyro[3]) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(REG_ACCEL_XOUT_H);
  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  // 14 bytes: accel x, y, z, temperature, gyro x, y, z.
  if (Wire.requestFrom(MPU_ADDR, 14, true) != 14) {
    return false;
  }

  accel[0] = readInt16();
  accel[1] = readInt16();
  accel[2] = readInt16();
  readInt16();  // temperature, not used
  gyro[0] = readInt16();
  gyro[1] = readInt16();
  gyro[2] = readInt16();
  return true;
}

void measureGyroBias() {
  long sumX = 0;
  long sumY = 0;
  long sumZ = 0;
  int used = 0;
  int16_t accel[3];
  int16_t gyro[3];

  for (int i = 0; i < BIAS_SAMPLES; i++) {
    if (readAxes(accel, gyro)) {
      sumX += gyro[0];
      sumY += gyro[1];
      sumZ += gyro[2];
      used++;
    }
    delay(5);
  }

  if (used == 0) {
    Serial.println("No gyro samples. The sensor stopped answering.");
    return;
  }

  gyroBiasX = (float)sumX / used;
  gyroBiasY = (float)sumY / used;
  gyroBiasZ = (float)sumZ / used;

  Serial.print("GYRO_BIAS ");
  Serial.print(gyroBiasX, 1);
  Serial.print(" ");
  Serial.print(gyroBiasY, 1);
  Serial.print(" ");
  Serial.print(gyroBiasZ, 1);
  Serial.println("  counts, subtracted from every reading");
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Wire.begin(PIN_SDA, PIN_SCL);

  byte who = readReg(REG_WHO_AM_I);
  Serial.print("WHO_AM_I 0x");
  Serial.println(who, HEX);
  if (who != 0x68) {
    Serial.println("Not an MPU6050 at 0x68. Check the wiring, then run the scanner.");
    while (true) {
      delay(1000);
    }
  }

  writeReg(REG_PWR_MGMT_1, 0x00);    // clear the sleep bit
  delay(100);
  writeReg(REG_ACCEL_CONFIG, 0x00);  // +/- 2 g
  writeReg(REG_GYRO_CONFIG, 0x00);   // +/- 250 deg/s
  delay(100);

  Serial.println("Hold the board still, measuring the gyro offset");
  measureGyroBias();
  Serial.println("Day 3: MPU6050");
}

void loop() {
  int16_t accel[3];
  int16_t gyro[3];

  if (!readAxes(accel, gyro)) {
    Serial.println("Read failed");
    delay(200);
    return;
  }

  float ax = accel[0] / ACCEL_COUNTS_PER_G;
  float ay = accel[1] / ACCEL_COUNTS_PER_G;
  float az = accel[2] / ACCEL_COUNTS_PER_G;

  // Accelerometer-only tilt, in degrees. Both read 0 with the board flat, and
  // both are meaningless while the board is moving.
  float tiltX = atan2(ay, az) * RAD_TO_DEG;
  float tiltY = atan2(-ax, sqrt(ay * ay + az * az)) * RAD_TO_DEG;

  // Vibration: how far the total acceleration is from 1 g.
  float magnitude = sqrt(ax * ax + ay * ay + az * az);
  float vib = fabs(magnitude - 1.0);

  // GYRO is the raw magnitude, which is the figure the resting 500 to 1000 was
  // measured as. GYRO_C is the same thing after the startup offset comes out,
  // and it is the one a threshold belongs on.
  float cx = gyro[0] - gyroBiasX;
  float cy = gyro[1] - gyroBiasY;
  float cz = gyro[2] - gyroBiasZ;
  float gyroRaw = sqrt((float)gyro[0] * gyro[0] + (float)gyro[1] * gyro[1] + (float)gyro[2] * gyro[2]);
  float gyroCorrected = sqrt(cx * cx + cy * cy + cz * cz);

  Serial.print("TILT_X ");
  Serial.print(tiltX, 1);
  Serial.print("  TILT_Y ");
  Serial.print(tiltY, 1);
  Serial.print("  VIB ");
  Serial.print(vib, 3);
  Serial.print("  GYRO ");
  Serial.print(gyroRaw, 2);
  Serial.print("  GYRO_C ");
  Serial.println(gyroCorrected, 2);

  delay(200);
}
