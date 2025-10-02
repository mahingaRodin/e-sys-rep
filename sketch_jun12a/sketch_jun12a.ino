/*
ROBOT FIRMWARE ver 1.1
Written by BENAX TECHNOLOGIES
*/

#include <SoftwareSerial.h>
#include <AFMotor.h> 

#define lights 7

// Define note frequencies for solfege
#define NOTE_DO 261
#define NOTE_RE 293
#define NOTE_MI 329
#define NOTE_FA 349
#define NOTE_SOL 392
#define NOTE_LA 440
#define NOTE_TI 493
#define NOTE_DO_UPPER 523

SoftwareSerial bluetooth(10, 9); // RX, TX

AF_DCMotor front_right(1, MOTOR12_64KHZ);
AF_DCMotor front_left(2, MOTOR12_64KHZ);
AF_DCMotor rear_left(3, MOTOR12_64KHZ);
AF_DCMotor rear_right(4, MOTOR12_64KHZ);

// Enum for motor directions
enum MotorDirection {
  MOVE_FORWARD,
  MOVE_BACKWARD,
  MOVE_STOP
};

// Declare function prototypes
void processCommands(String mString);
void controlLights(bool state, int duration = 0);
void handleMovement(MotorDirection direction, String &command, const char *key);
void handleTurn(MotorDirection leftDir, MotorDirection rightDir, String &command, const char *key);
void handleStop(String &command);
void moveMotors(MotorDirection fl, MotorDirection rl, MotorDirection fr, MotorDirection rr, int duration);
void setMotorDirection(MotorDirection fl, MotorDirection rl, MotorDirection fr, MotorDirection rr);
void stopMotors(int duration);
int extractDuration(String duration_in_sec);
void welcomeTX();
void setMotorSpeed(int fl, int rl, int fr, int rr);

void setup() {
  Serial.begin(9600); 
  pinMode(lights, OUTPUT); 
  bluetooth.begin(9600);
  setMotorSpeed(255, 255, 255, 255);
}

void loop() {
  if (bluetooth.available()) {
    String mString = bluetooth.readStringUntil('\n');
    processCommands(mString);
  }
}

void processCommands(String mString) {
  mString.trim();
  mString.replace("  ", " ");
  while (mString.indexOf("  ") != -1) {
      mString.replace("  ", " ");
  }

  // Split the commands by semicolon
  int startIndex = 0;
  int endIndex;
  while ((endIndex = mString.indexOf(';', startIndex)) != -1) {
    String command = mString.substring(startIndex, endIndex);
    processCommand(command);
    startIndex = endIndex + 1;
  }
  // Process the last command
  String lastCommand = mString.substring(startIndex);
  processCommand(lastCommand);
}

void processCommand(String mString) {
  mString.trim();
  mString.replace("  ", " ");
  while (mString.indexOf("  ") != -1) {
      mString.replace("  ", " ");
  }

  if (mString.length() > 0) {
    Serial.println(mString);

    if (mString.indexOf("forward") >= 0) {
      handleMovement(MOVE_FORWARD, mString, "forward");
    } else if (mString.indexOf("reverse") >= 0) {
      handleMovement(MOVE_BACKWARD, mString, "reverse");
    } else if (mString.indexOf("left") >= 0) {
      handleTurn(MOVE_BACKWARD, MOVE_FORWARD, mString, "left");
    } else if (mString.indexOf("right") >= 0) {
      handleTurn(MOVE_FORWARD, MOVE_BACKWARD, mString, "right");
    } else if (mString.indexOf("stop") >= 0) {
      handleStop(mString);
    } else if (mString.indexOf("lights on") >= 0) {
      controlLights(true, 25);
    } else if (mString.indexOf("lights off") >= 0) {
      controlLights(false, 25);
    } else if (mString.indexOf("Can you hear me?") >= 0) {
      welcomeTX();
    }
  }
}

void handleMovement(MotorDirection direction, String &command, const char *key) {
  controlLights(true, 25);
  command.replace(key, "");
  command.trim();
  int duration = (command.length() > 0) ? extractDuration(command) : 100;
  moveMotors(direction, direction, direction, direction, duration);
}

void handleTurn(MotorDirection leftDir, MotorDirection rightDir, String &command, const char *key) {
  controlLights(true, 25);
  command.replace(key, "");
  command.trim();
  int duration = (command.length() > 0) ? extractDuration(command) : 100;
  moveMotors(leftDir, leftDir, rightDir, rightDir, duration);
}

void handleStop(String &command) {
  controlLights(true, 25);
  command.replace("stop", "");
  command.trim();
  int duration = (command.length() > 0) ? extractDuration(command) : 100;
  stopMotors(duration);
}

void moveMotors(MotorDirection fl, MotorDirection rl, MotorDirection fr, MotorDirection rr, int duration) {
  setMotorDirection(fl, rl, fr, rr);
  delay(duration);
  stopMotors(100);
}

void setMotorDirection(MotorDirection fl, MotorDirection rl, MotorDirection fr, MotorDirection rr) {
  front_left.run(fl == MOVE_FORWARD ? FORWARD : BACKWARD);
  rear_left.run(rl == MOVE_FORWARD ? FORWARD : BACKWARD);
  front_right.run(fr == MOVE_FORWARD ? FORWARD : BACKWARD);
  rear_right.run(rr == MOVE_FORWARD ? FORWARD : BACKWARD);
}

void stopMotors(int duration) {
  front_left.run(RELEASE);
  rear_left.run(RELEASE);
  front_right.run(RELEASE);
  rear_right.run(RELEASE);
  delay(duration);
}

void controlLights(bool state, int duration) {
  digitalWrite(lights, state ? HIGH : LOW);
  if (duration > 0) {
    delay(duration);
    digitalWrite(lights, LOW);
  }
}

int extractDuration(String duration_in_sec) {
  float duration_in_sec_float = duration_in_sec.toFloat();
  return (int)(duration_in_sec_float * 1000); // Convert to milliseconds
}

void welcomeTX() {
  int melody[] = { NOTE_DO_UPPER, NOTE_TI, NOTE_LA, NOTE_SOL, NOTE_FA, NOTE_MI, NOTE_RE, NOTE_DO };
  int noteDurations[] = { 2, 2, 2, 8, 8, 8, 8, 1 };
  
  for (int i = 0; i < sizeof(melody) / sizeof(melody[0]); i++) {
    int duration = 1000 / noteDurations[i];
    if (melody[i] != 0) {
      tone(lights, melody[i], duration); // Play the note on the buzzer
    } else {
      noTone(lights);
    }
    delay(duration * 1.1); // Add a small delay between notes
  }
  delay(2000); // Add a longer pause between repetitions
}

void setMotorSpeed(int fl, int rl, int fr, int rr) {
  front_left.setSpeed(fl);
  rear_left.setSpeed(rl);
  front_right.setSpeed(fr);
  rear_right.setSpeed(rr);
}