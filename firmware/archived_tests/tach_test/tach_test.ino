volatile unsigned long pulseCount = 0;

const byte tachPin = 2;

const int pulsesPerRevolution = 2;

unsigned long lastTime = 0;

void countPulse() {
  pulseCount++;
}

void setup() {
  Serial.begin(9600);

  pinMode(tachPin, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(tachPin), countPulse, FALLING);

  Serial.println("VitalMax Tach Test Started");
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastTime >= 1000) {
    noInterrupts();
    unsigned long pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    float rpm = (pulses * 60.0) / pulsesPerRevolution;

    Serial.print("Pulses/sec: ");
    Serial.print(pulses);
    Serial.print(" | RPM: ");
    Serial.println(rpm);

    lastTime = currentTime;

    if (rpm < 1200) {
      Serial.println("Status: WARNING Likely fault with airflow restriction or fan load");
    } else {
      Serial.println("Status: NORMAL Fan Speed within baseline");
    }
  }
}