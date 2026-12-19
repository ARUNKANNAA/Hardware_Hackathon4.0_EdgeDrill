#include <Arduino.h>
#include <CatTinyML.h>
#include <Wire.h>
#include <DHT.h>

// ---------- Pins ----------
#define SDA_PIN   4
#define SCL_PIN   5
#define DHT_PIN   6
#define ACS_PIN   2
#define DHT_TYPE  DHT11

// ---------- MPU6050 (direct register access) ----------
#define MPU_ADDR        0x68
#define REG_WHO_AM_I    0x75
#define REG_PWR_MGMT_1  0x6B
#define REG_CONFIG      0x1A
#define REG_ACCEL_CFG   0x1C
#define REG_ACCEL_XOUT  0x3B
const float ACCEL_LSB_PER_G = 4096.0;      // +-8 g range
const float G_TO_MS2        = 9.80665;

float ax,ay,az;
bool mpuWrite(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(val);
  return Wire.endTransmission() == 0;
}

bool mpuRead(uint8_t reg, uint8_t *buf, size_t n) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)MPU_ADDR, (size_t)n, true) != n) return false;
  for (size_t i = 0; i < n; i++) buf[i] = Wire.read();
  return true;
}

bool mpuReadAccel() {
  uint8_t b[6];
  if (!mpuRead(REG_ACCEL_XOUT, b, 6)) return false;
  int16_t rx = (int16_t)((b[0] << 8) | b[1]);
  int16_t ry = (int16_t)((b[2] << 8) | b[3]);
  int16_t rz = (int16_t)((b[4] << 8) | b[5]);
  ax = rx / ACCEL_LSB_PER_G * G_TO_MS2;
  ay = ry / ACCEL_LSB_PER_G * G_TO_MS2;
  az = rz / ACCEL_LSB_PER_G * G_TO_MS2;
  return true;
}

float samples[100][3];
float tempC=NAN, humidity=NAN;
uint32_t lastDHT=0;
// Set both from measurements at the ADC input. Zero sensitivity disables amps.
const float zeroMV=0, mvPerAmp=0;

bool initIMU(){
  uint8_t who=0;
  if(!mpuRead(REG_WHO_AM_I,&who,1) || who!=0x68) return false;
  if(!mpuWrite(REG_PWR_MGMT_1,0x80)) return false;
  delay(100);
  if(!mpuWrite(REG_PWR_MGMT_1,1)) return false;
  delay(10);
  return mpuWrite(REG_CONFIG,0) && mpuWrite(REG_ACCEL_CFG,0x10);
}
void setup(){
  Serial.begin(115200);
  delay(1500);
  while(!Wire.begin(SDA_PIN,SCL_PIN,400000)){
    Serial.println("I2C startup failed");
    delay(1000);
  }
  analogReadResolution(12);
  Serial.println("GLYPH S3 | MPU6050 SDA 4 SCL 5 | DHT 6 ADC 2");
}
void loop(){
  static DHT dht(DHT_PIN,DHT11);
  static bool started=false, imu=false;
  if(!started){ dht.begin(); started=true; }
  if(millis()-lastDHT>=2500){
    lastDHT=millis(); tempC=dht.readTemperature(); humidity=dht.readHumidity();
  }
  if(!imu && !initIMU()){Serial.println("Check MPU6050 wiring and power");delay(1000);return;}
  imu=true;
  float sum=0,sq=0;
  uint32_t start=micros();
  for(int i=0;i<100;i++){
    uint32_t target=start+(i*1000000UL)/688;
    while((int32_t)(micros()-target)<0) delayMicroseconds(5);
    if(micros()-target>700){Serial.println("Timing error, discarded window");delay(1);return;}

    if(!mpuReadAccel()){
      imu=false;
      Serial.println("MPU read failed, discarding window");
      return;
    }
    samples[i][0]=ax;
    samples[i][1]=ay;
    samples[i][2]=az;
    float mv=analogReadMilliVolts(ACS_PIN);
    sum+=mv; sq+=(mv-zeroMV)*(mv-zeroMV);
  }
  float s[3];
  int result=classify(samples,s);
  const char *labels[]={"FAILING","HEALTHY","IDLE"};
  if(result>=0) Serial.printf("%s score %.2f | %.1f C %.0f %%RH | ADC %.1f mV",labels[result],s[result],tempC,humidity,sum/100);
  if(mvPerAmp>0) Serial.printf(" approx %.3f A RMS",sqrtf(sq/100)/mvPerAmp);
  Serial.println();
  delay(10);
}
