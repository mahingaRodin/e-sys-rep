#include <Stepper.h>

const int stepsPerRevolution = 2048;  
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);

bool systemEnabled = true;

int degreesToSteps(float degrees) {
  return (int)(degrees * (stepsPerRevolution / 360.0));
}

void setup() {
  myStepper.setSpeed(9);
  Serial.begin(9600);
  Serial.println("Stepper system ready. Commands:");
  Serial.println("F90 = Forward 90°, B45 = Backward 45°, STOP = stop, START = resume");
}

void loop() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();

    if (command.equalsIgnoreCase("STOP")) {
      systemEnabled = false;
      Serial.println("System Stopped.");
    } 
    else if (command.equalsIgnoreCase("START")) {
      systemEnabled = true;
      Serial.println("System Started.");
    } 
    else if (systemEnabled) {
      if (command.charAt(0) == 'F') {
        int angle = command.substring(1).toInt();
        Serial.print("Forward "); Serial.print(angle); Serial.println("°");
        myStepper.step(degreesToSteps(angle));
      }
      else if (command.charAt(0) == 'B') {
        int angle = command.substring(1).toInt();
        Serial.print("Backward "); Serial.print(angle); Serial.println("°");
        myStepper.step(-degreesToSteps(angle));
      }
    }
  }
}
