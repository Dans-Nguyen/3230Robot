int MiscStates(int state){
  switch(stateG) {
    case 1:{ // Reverse conveyor for some time
      // record time once
      if (!servoTimingG){
        servoStartTG = millis();
        servoTimingG = true;
      }

      leverServo.setAngle(leverState2);

      if ((millis() - servoStartTG) >= 4000UL){ 
        leverServo.setAngle(leverState1);
        servoTimingG = false;
        stateG = 0;
      }

    break;}

    case 2:{ // Press ship button
      // record time once
      if (!servoTimingG){
        servoStartTG = millis();
        servoTimingG = true;
      }

      shipButtonServo.setAngle(shipButtonState2);

      if ((millis() - servoStartTG) >= 1000UL){ 
        shipButtonServo.setAngle(shipButtonState1);
        servoTimingG = false;
        stateG = 0;
      }
    
    break;}
  }

  return stateG;
}