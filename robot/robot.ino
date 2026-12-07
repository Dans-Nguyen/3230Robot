// Component classes
#include "components/SharpGP2Y0A21YK0F.h"
#include "components/QTRMD08RC.h"
#include "components/MD_TCS_3200.h"
#include "components/Hall_Effect.h"
#include "components/LTR_4206E_IR.h"
#include "components/LimSwitch.h"
#include "components/Motor20D.h"
#include "components/ServoControl.h"
#include <Encoder.h>

// Automation classes
#include "automation/PID.h"
#include "automation/DriveControl.h"
#include "automation/LineFollow.h"
#include "automation/DetectBlock.h"
#include "automation/ReceiveOrder.h"
#include "automation/DriveTrajectory.h"
#include "automation/RackTrajectory.h"
#include "automation/WallFollow.h"
#include "automation/SerialCommsMega.h"

// Initialize PID objects
PID lineFollowPID(100, 0, 0.1f);  // PID object for line following
PID wallFollowPID(20.0f, 0, 0.15f);  // PID object for wall following
PID driveTraj1PID(100.0f, 2.0f, 0.0f); // PID object for wheel 1 drive trajectory
PID driveTraj2PID(100.0f, 2.0f, 0.0f); // PID object for wheel 2 drive trajectory
PID rackTrajPID(400, 0, 0); // PID object for rack trajectory

// Initialize encoder objects
Encoder enc1(19, 18); // Wheel 1 encoder
Encoder enc2(20, 21); // Wheel 2 encoder
Encoder enc3(3, 22);  // Rack motor encoder

// Initialize Objects
DriveControl drive;
SharpGP2Y0A21YK0F distSensorF(A4, 0.2);
SharpGP2Y0A21YK0F distSensorR(A5, 0.2);
QTRMD08RC lineSensor({37, 36, 39, 38, 41, 40, 43, 42});
LineFollow lineFollow(lineSensor, drive, lineFollowPID);
MD_TCS3200 colorSensor(27, 28, 29, 30, 31, 26);
Hall_Effect hallEffect(A2);
DetectBlock detectBlock(colorSensor, hallEffect);
LTR_4206E_IR IR(25);
ReceiveOrder order(IR, 10.0f);
LimSwitch limSwitch(53);
WallFollow wallFollow(distSensorR, drive, wallFollowPID);
SerialCommsMega SerialMega(Serial2, 115200UL); // Must match uno's baud rate of 115200

// Servo angle states
float pickButtonState1 = 90;
float paddleState1 = 0;
float shipButtonState1 = 30;
float leverState1 = 5;

float pickButtonState2 = 25;
float paddleState2 = 90;
float shipButtonState2 = 100;
float leverState2 = 125;

// servo objects
ServoControl pickButtonServo(46, pickButtonState1);
ServoControl paddleServo(44, paddleState1);
ServoControl shipButtonServo(12, shipButtonState1);
ServoControl leverServo(13, leverState1);

const int IN1 = 5;   // PWM pin -> L298N IN1. Give signal to extend
const int IN2 = 6;   // PWM pin -> L298N IN2. Give signal to retract
Motor20D motor20D(5, 6);


// Drive motor physical parameters
// GR = 50;            // gear ratio
// countsPerRev = 64;  // encoder counts per Rev
// rw = 4.2;           // wheel radius in cm
// D = 21.7;           // distance between wheels in cm

DriveTrajectory driveTrajectory(50.0f, 64, 4.2f, 21.7f, drive, 
                                enc1, enc2, driveTraj1PID, driveTraj2PID); 

// RnP motor physical parameters
// GR = 78;
// countsPerRev = 20;
// rw = 1.252;

RackTrajectory rackTrajectory(78.0f, 20, 1.252f, 
                              motor20D, enc3, limSwitch, rackTrajPID);

// Time variables
double t, t_old, deltaT, t0 = 0;
unsigned long wallFollowStartT = 0;
unsigned long servoStartT = 0;  // Servo time variable for pick station buttomn
unsigned long servoStartTG = 0; // Servo time variable for Ginny servos
unsigned long blockProcessT = 0;
unsigned long pickButtonT = 0;
unsigned long lastBlockDetectionT = 0;

// bools
bool wallFollowTiming = false;
bool servoTiming = false;
bool servoTimingG = false;
bool blockProcessTiming = false;
bool orderCleared = false;
bool pickButtonPressed = false;

// Initialize data storage variables
float rackSpeed = 15.0f; // rack speed in cm/s

// Active order storage variable
uint8_t activeOrder[ReceiveOrder::MAX_BLOCKS] = {0, 1, 0, 0, 0};
uint8_t activeOrderCount = 0;

const unsigned long PICK_INTERVAL_MS = 8000UL;

// Initialize state variables
int receivedState = 0;
int state = 0;
int stateG = 0; // State variables for Ginny

void setup() {
  Serial.begin(57600);      // for Serial Monitor messages
  SerialMega.begin();   

  // begin componenet objects
  drive.begin();
  distSensorF.begin();
  lineSensor.begin();
  colorSensor.begin();
  IR.begin();
  IR.setTimeout(8000); // Timeout is longer than slowest signal (3333 micros) 
                       // and shorter than LED-off gap (100000 micros)
  limSwitch.begin();
  motor20D.begin();

  // initialize servo objects

  pickButtonServo.begin();  
  paddleServo.begin();
  shipButtonServo.begin();
  leverServo.begin();
  

  t0 = micros()/1000000.; // initialize time in seconds
}

void loop() {
  // Some objects need to check for updates every loop
  SerialMega.update();

  if (SerialMega.stateAvailable) {
    receivedState = SerialMega.getState();

    // Set Ginny state if Mega receives special state value
    if (receivedState == 512) { // Reverse conveyor
      stateG = 1;
      Serial.print("Set stateG to: ");
      Serial.println(stateG);
    } else if (receivedState == 513) { // Ship button
      stateG = 2;
      Serial.print("Set stateG to: ");
      Serial.println(stateG);
    } else { // Default to setting Percy state
      state = receivedState;
      Serial.print("Set state to: ");
      Serial.println(state);
    }


  } else if (SerialMega.arrayAvailable){
    const uint8_t* receivedOrder = SerialMega.getArray();

    for (uint8_t i = 0; i < SerialCommsMega::MAX_ARRAY_SIZE; i++) {
        activeOrder[i] = receivedOrder[i];
        Serial.print(activeOrder[i]);
        Serial.print("\t");
    }

    Serial.println("");
  }
  

  // Set state manually from Serial
  if (Serial.available() > 0) {
    int requestedState = Serial.parseInt();

    if (requestedState != 999) {
        state = requestedState;
    }

    while (Serial.available() > 0) {
        Serial.read();
    }
    //Serial.print("Set state to: ");
    //Serial.println(state);
  }

  // LEAVING START AREA 0 - 3
  StartStates();

  // PICKING STATION TRAJECTORY 4 - 6
  PickStationTrajStates();

  // LOOP 49 ONWARDS
  LoopCases();

  // GINNY 1-2
  MiscStates(); 

  // TEST CASES
  TestStates();
  //Serial.println(state);
}
