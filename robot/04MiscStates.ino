void MiscStates(){
  switch(stateG) {
    case 1:{ // Reverse conveyor for some time
      // record time once
      if (!servoTimingG){
        servoStartTG = millis();
        servoTimingG = true;
      }

      leverServo.setAngle(leverState2);

      if ((millis() - servoStartTG) >= 3900UL){ 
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
        stateG = 3;
      }
    
    break;}

    case 3:{ // reverse belt to clear belt
      if (!servoTimingG){
        servoStartTG = millis();
        servoTimingG = true;
      }

      leverServo.setAngle(leverState2);

      if ((millis() - servoStartTG) >= 21500UL){ 
        leverServo.setAngle(leverState1);
        servoTimingG = false;
        stateG = 0;

        // reset Uno order
        for (uint8_t i = 0; i < SerialCommsMega::MAX_ARRAY_SIZE; i++) {
          activeOrder[i] = 0;
        }
        
        activeOrderCount = 0;
        SerialMega.sendArray(activeOrder);

        state = 49;
      }
    break;}

  }

}
