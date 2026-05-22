#include <Servo.h>

Servo myServo;

// ---------------- PINS ----------------

// LDR pins
int ldr1 = A1;
int ldr2 = A2;

// Rain sensor
int rainSensor = A3;

// Solar panel
int solarPanel = A0;

// Servo pin
int servoPin = 9;


// ---------------- VARIABLES ----------------

// Servo starting position
int pos = 90;

// LDR threshold
int threshold = 25;

// Rain threshold
int rainThreshold = 500;


// ---------------- SETUP ----------------

void setup() {

  // Serial communication for website
  Serial.begin(9600);

  // Attach servo
  myServo.attach(servoPin);

  // Start servo at center
  myServo.write(pos);

  delay(1000);
}


// ---------------- LOOP ----------------

void loop() {

  // Read sensor values
  int value1 = analogRead(ldr1);

  int value2 = analogRead(ldr2);

  int rainValue = analogRead(rainSensor);

  int solarValue = analogRead(solarPanel);


  // ---------------- RAIN PROTECTION ----------------

  if (rainValue < rainThreshold) {

    // Move panel to safe position
    pos = 0;

    myServo.write(pos);

    Serial.println("RAIN DETECTED");
  }

  // ---------------- SUN TRACKING ----------------

  else {

    // Difference between LDRs
    int diff = value1 - value2;

    // Move only if difference is enough
    if (abs(diff) >= threshold) {

      // LDR1 has more light
      if (value1 > value2) {

        // Faster movement
        pos = pos + 2;
      }

      // LDR2 has more light
      else if (value2 > value1) {

        // Faster movement
        pos = pos - 2;
      }

      // Servo safety limits
      pos = constrain(pos, 10, 170);

      // Move servo
      myServo.write(pos);

      // Faster response
      delay(15);
    }
  }


  // ---------------- SEND DATA TO WEBSITE ----------------

  Serial.print(value1);
  Serial.print(",");

  Serial.print(value2);
  Serial.print(",");

  Serial.print(rainValue);
  Serial.print(",");

  Serial.print(pos);
  Serial.print(",");

  Serial.println(solarValue);


  // ---------------- OPTIONAL STATUS ----------------

  if (abs(value1 - value2) < threshold) {

    Serial.println("BALANCED");
  }

  delay(300);
}