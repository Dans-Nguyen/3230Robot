void LoopCases(){

  // LOOPING CASES
  switch(state){
    case 49:{
      // Start Uno
      SerialMega.sendState((int)1);
      
      // get order
      order.update();
      
      if (order.available()) {

        // Clear order
        for (uint8_t i = 0; i < SerialCommsMega::MAX_ARRAY_SIZE; i++) {
          activeOrder[i] = 0;
        }

        activeOrderCount = order.count();

        for (uint8_t i = 0; i < activeOrderCount; i++) {
          activeOrder[i] = order.block(i);
        }

        // print order
        for (uint8_t i = 0; i < SerialCommsMega::MAX_ARRAY_SIZE; i++) {
          Serial.print(activeOrder[i]);
          Serial.print('\t');
        }
        Serial.println();

        order.clear(); // clear after copying order

        SerialMega.sendArray(activeOrder); // send order to uno

        state = 50;

      }
    break;}

    case 50: { // Move rack to init position; press pick button only every X ms

    if (rackTrajectory.state == RackTrajectory::IDLE) {
      rackTrajectory.setPosition(10, rackSpeed);
    }

    rackTrajectory.update();

    // Wait until the next dispense is allowed
    if (!servoTiming) {
      pickButtonServo.setAngle(pickButtonState1);  // released position

      if (pickButtonT == 0 ||
          millis() - pickButtonT >= PICK_INTERVAL_MS) {

        servoStartT = millis();
        pickButtonT = servoStartT;             // records start of this press
        servoTiming = true;
        pickButtonServo.setAngle(pickButtonState2); // press button
      }

      break;  // remain in state 50 while waiting
    }

    // Keep button pressed for 1 second
    pickButtonServo.setAngle(pickButtonState2);

    if (rackTrajectory.state == RackTrajectory::IDLE &&
        millis() - servoStartT >= 1000UL) {

      pickButtonServo.setAngle(pickButtonState1);
      servoTiming = false;
      lastBlockDetectionT = millis();

      if (stateG != 3) {
        state = 51;
      }
    }

    break;}

    case 51:{ // wait for block detection. Skip if no block is detected for some time
      detectBlock.update();

      if (detectBlock.blockDetected()) {
        lastBlockDetectionT = millis();
        state = 52;

      } else if (millis() - lastBlockDetectionT >= PICK_INTERVAL_MS) {
        state = 54;
      }


    break;}

    case 52:{ // process block
      if (!blockProcessTiming){
        blockProcessT = millis();
        blockProcessTiming = true;
      }

      detectBlock.update();

      if (millis() - blockProcessT > 500UL){ // wait .5 s
        bool colorIsListed = false;

        for (uint8_t i = 0; i < SerialCommsMega::MAX_ARRAY_SIZE; i++) {
          if (detectBlock.getColor() == activeOrder[i]) {
            colorIsListed = true;
            break;
          }
        }
        
        if(!colorIsListed || detectBlock.isMagnet()){
          // discard block
          state = 53;
        } else{
          // keep block
          state = 54;
        }
      }

    break;}

    case 53:{ // push block
      if (rackTrajectory.state == RackTrajectory::IDLE) {
        rackTrajectory.setPosition(20.0, rackSpeed);
      }

      rackTrajectory.update();

      if (rackTrajectory.state == RackTrajectory::IDLE) {
        state = 54;                  // Advance to next robot state
      }
    break;}


    case 54:{ // wait for old block to leave detector
      detectBlock.update();

      if (!detectBlock.blockDetected()) {
        blockProcessTiming = false;
        state = 50;
      }
    break;}
    

  }
}