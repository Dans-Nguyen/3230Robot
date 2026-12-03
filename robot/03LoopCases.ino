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

    case 50:{ // set rack to init position and hit picking station button
      // record time once
      if (!servoTiming){
        servoStartT = millis();
        servoTiming = true;
      }

      

      if (rackTrajectory.state == RackTrajectory::IDLE) {
        rackTrajectory.setPosition(10, rackSpeed);
      }

      rackTrajectory.update();

      pickButtonServo.setAngle(pickButtonState2);
      //Serial.println(servoStartT);

      if ((rackTrajectory.state == RackTrajectory::IDLE 
          && (millis() - servoStartT) >= 1000UL)){ 
        pickButtonServo.setAngle(pickButtonState1);
        servoTiming = false;
        
        state = 51;
      }

      

    break;}

    case 51:{ // wait for block detection. Skip if no block is detected for 5 s
      if (!pickButtonPressed) {
        pickButtonT = millis();
        pickButtonPressed = true;
      }

      detectBlock.update();
      if(detectBlock.blockDetected()){
        state = 52;
      }

      if (millis() - pickButtonT >= 5000UL){
        pickButtonPressed = false;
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