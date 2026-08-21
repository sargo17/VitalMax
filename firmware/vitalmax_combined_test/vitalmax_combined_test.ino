#include <Wire.h>
#include <Adafruit_INA219.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// INA219 current/voltage sensor
Adafruit_INA219 ina219;

// Fan tach/RPM setup
volatile unsigned long pulseCount = 0;
const byte tachPin = 2;
const int pulsesPerRevolution = 2;

// DS18B20 temperature setup
const byte tempPin = 4;
OneWire oneWire(tempPin);
DallasTemperature tempSensor(&oneWire);

// Timing
unsigned long lastTime = 0;
const unsigned long sampleInterval = 1000; // 1 second

void countPulse() {
  pulseCount++;
}

void setup() {
  Serial.begin(9600);

  // Fan tach input
  pinMode(tachPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(tachPin), countPulse, FALLING);

  // Start INA219
  if (!ina219.begin()) {
    Serial.println("Failed to find INA219. Check wiring.");
    while (1) {
      delay(10);
    }
  }

  // Start temperature sensor
  tempSensor.begin();

  Serial.println("VitalMax Combined Test Started");
  Serial.println("Voltage_V, Current_mA, Power_mW, Pulses_per_sec, RPM, Temperature_C");
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastTime >= sampleInterval) {
    // Safely copy and reset tach pulse count
    noInterrupts();
    unsigned long pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    // Calculate RPM
    float rpm = (pulses * 60.0) / pulsesPerRevolution;

    // Read INA219
    float voltage_V = ina219.getBusVoltage_V();
    float current_mA = ina219.getCurrent_mA();
    float power_mW = ina219.getPower_mW();

    // Read DS18B20
    tempSensor.requestTemperatures();
    float tempC = tempSensor.getTempCByIndex(0);

    // Print CSV-style line
    Serial.print(voltage_V);
    Serial.print(", ");
    Serial.print(current_mA);
    Serial.print(", ");
    Serial.print(power_mW);
    Serial.print(", ");
    Serial.print(pulses);
    Serial.print(", ");
    Serial.print(rpm);
    Serial.print(", ");
    Serial.println(tempC);

    lastTime = currentTime;
  }
}