#include <Servo.h>
Servo servo1;

// === Pin Setup ===
const int trigPin = 11;      // Ultrasonic Trigger (working pin)
const int echoPin = 12;      // Ultrasonic Echo (working pin)
const int potPin  = A0;      // Moisture Sensor
const int servoPin = 8;      // Servo Motor

// === Variables ===
long duration;
float distance = 0;
int soil = 0;
int fsoil = 0;

int maxDryValue = 50;        // % above this = wet waste
int Ultra_Distance = 15;     // Detection distance (cm)

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  servo1.attach(servoPin);

  servo1.write(90);          // Center position
  delay(500);

  Serial.println("=== Wet & Dry Dustbin System Initialized ===");
  Serial.println("Ultrasonic + Moisture + Servo Ready");
  Serial.println("--------------------------------------------");
}

void loop() {
  // --- Measure Distance (Ultrasonic) ---
  distance = 0;
  for (int i = 0; i < 2; i++) {   // Average of 2 readings for stability
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    duration = pulseIn(echoPin, HIGH, 25000); // 25ms timeout
    distance += duration * 0.034 / 2;
    delay(10);
  }
  distance /= 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // --- If object is detected within range ---
  if (distance < Ultra_Distance && distance > 1) {
    delay(1000);

    // --- Read moisture sensor (average of 3 readings) ---
    fsoil = 0;
    for (int i = 0; i < 3; i++) {
      soil = analogRead(potPin);
      soil = constrain(soil, 485, 1023);          // Sensor calibration range
      fsoil += map(soil, 485, 1023, 100, 0);      // Convert to % moisture
      delay(75);
    }
    fsoil /= 3;

    Serial.print("Moisture: ");
    Serial.print(fsoil);
    Serial.print("% | Distance: ");
    Serial.print(distance);
    Serial.print(" cm");

    // --- Determine Waste Type ---
    if (fsoil > maxDryValue) {
      Serial.println(" ==> WET Waste Detected");
      servo1.write(160);   // Move servo to wet bin
      delay(3000);
    } else {
      Serial.println(" ==> DRY Waste Detected");
      servo1.write(20);    // Move servo to dry bin
      delay(3000);
    }

    // --- Return Servo to Neutral ---
    servo1.write(90);
    Serial.println("Servo returned to neutral position.");
    Serial.println("--------------------------------------------");
  }

  delay(1000);
}
