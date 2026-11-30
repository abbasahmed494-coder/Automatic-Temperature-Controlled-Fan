#include <Arduino.h>

#define TEMP_SENSOR A0
#define FAN_PIN 10

const float FAN_ON_TEMP = 30.0;
const float FAN_OFF_TEMP = 28.0;

bool fanRunning = false;
int fanSpeed = 0;

void setup() {
  Serial.begin(9600);

  pinMode(FAN_PIN, OUTPUT);

  analogWrite(FAN_PIN, 0);

  Serial.println("Automatic Temperature-Controlled Fan");
}

void loop() {

  // Read temperature sensor
  int sensorValue = analogRead(TEMP_SENSOR);

  // Convert ADC value to voltage
  float voltage = sensorValue * (5.0 / 1023.0);

  // TMP36 temperature conversion
  float temperature = (voltage - 0.5) * 100.0;

  // Hysteresis control
  if (temperature >= FAN_ON_TEMP) {
    fanRunning = true;
  }
  else if (temperature <= FAN_OFF_TEMP) {
    fanRunning = false;
  }

  // Calculate fan speed
  if (fanRunning) {
    fanSpeed = map(
      constrain((int)(temperature * 10), 300, 400),
      300, 400,
      100, 255
    );
  }
  else {
    fanSpeed = 0;
  }

  // Apply PWM
  analogWrite(FAN_PIN, fanSpeed);

  // Display results
  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.print(" C | Fan: ");

  Serial.print(fanRunning ? "ON" : "OFF");

  Serial.print(" | PWM: ");
  Serial.println(fanSpeed);

  delay(1000);
}
