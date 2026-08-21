#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;

void setup() {
  Serial.begin(9600);

  if (!ina219.begin()) {
    Serial.println("Failed to find INA219. Check wiring.");
    while (1) {
      delay(10);
    }
  }

  Serial.println("VitalMax INA219 Test Started");
  Serial.println("Voltage_V, Current_mA, Power_mW");
}

void loop() {
  float voltage_V = ina219.getBusVoltage_V();
  float current_mA = ina219.getCurrent_mA();
  float power_mW = ina219.getPower_mW();

  Serial.print(voltage_V);
  Serial.print(", ");
  Serial.print(current_mA);
  Serial.print(", ");
  Serial.println(power_mW);

  delay(1000);
}