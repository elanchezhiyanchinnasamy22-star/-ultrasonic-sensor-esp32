#include "thingProperties.h"

#define TRIG_PIN 5
#define ECHO_PIN 18
#define BUZZER_PIN 19

#define THRESHOLD 20.0

float duration;

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  initProperties();

  ArduinoCloud.begin(
    ArduinoIoTPreferredConnection
  );

  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
}

void loop() {
  ArduinoCloud.update();

  // Send ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo duration
  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  String newStatus;

  if (duration == 0) {
    distance = 0;
    newStatus = "Sensor Timeout";
    digitalWrite(BUZZER_PIN, LOW);
  }
  else {
    distance = (duration * 0.0343) / 2;

    if (distance <= THRESHOLD) {
      newStatus = "Object Detected";
      digitalWrite(BUZZER_PIN, HIGH);
    }
    else {
      newStatus = "No Object Detected";
      digitalWrite(BUZZER_PIN, LOW);
    }
  }

  if (newStatus != sensorStatus) {
    sensorStatus = newStatus;
  }

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  Serial.print("Status: ");
  Serial.println(sensorStatus);

  delay(500);
}

