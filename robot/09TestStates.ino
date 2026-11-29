int TestStates(int state){
  switch(state){
    // 120 state for testing order reception
    case 120:{
      float frequency = IR.getFrequency();
      Serial.println(frequency);
      if (order.update()) {
        activeOrderCount = order.count();
        
        // A complete start → colors → end message was received.
        for (uint8_t i = 0; i < order.count(); i++) {
          activeOrder[i] = order.block(i); // store block color to activeOrder
          //Serial.println(activeOrder[i]);
          if(activeOrder[i] == 1){
            Serial.println("RED");
          } else if(activeOrder[i] == 2){
            Serial.println("YELLOW");
          } else if(activeOrder[i] == 3){
            Serial.println("BLUE");
          }

        }

        state = 999;
      }
      
    break;}

    // 121 state for testing block detection
    case 121:{
      detectBlock.update();
      int blockColor = detectBlock.getColor();
      bool isMagnet = detectBlock.isMagnet();
      bool blockDetected = detectBlock.blockDetected();
      Serial.print(blockColor);
      Serial.print(isMagnet);
      Serial.println(blockDetected);
      
    break;}

    case 122: { // send state
      SerialMega.sendState((int)300);
      state = 0;
      break;
    }

    case 123: { // send array
      const uint8_t activeOrder[SerialCommsMega::MAX_ARRAY_SIZE] = {0, 1, 2, 0, 2};
      SerialMega.sendArray(activeOrder);
      state = 0;
    break;}


    // STATES FOR TESTING ACTUATION
    case 400:{
      // record time once
      if (!servoTiming){
        servoStartT = millis();
        servoTiming = true;
      }

      pickButtonServo.setAngle(pickButtonState2);

      if (millis() - servoStartT >= 2000UL){ // stop after 2 s 
        pickButtonServo.setAngle(pickButtonState1);
        servoTiming = false;
        state = 999;
      }
    break;}

    case 401:{
      // record time once
      if (!servoTiming){
        servoStartT = millis();
        servoTiming = true;
      }

      paddleServo.setAngle(paddleState2);

      if (millis() - servoStartT >= 2000UL){ // stop after 2 s 
        paddleServo.setAngle(paddleState1);
        servoTiming = false;
        state = 999;
      }
    break;}

    case 402:{
      // record time once
      if (!servoTiming){
        servoStartT = millis();
        servoTiming = true;
      }

      shipButtonServo.setAngle(shipButtonState2);

      if (millis() - servoStartT >= 2000UL){ // stop after 2 s  
        shipButtonServo.setAngle(shipButtonState1);
        servoTiming = false;
        state = 999;
      }
    break;}

    case 403:{
      // record time once
      if (!servoTiming){
        servoStartT = millis();
        servoTiming = true;
      }

      leverServo.setAngle(leverState2);

      if (millis() - servoStartT >= 2000UL){ // stop after 2 s  
        leverServo.setAngle(leverState1);
        servoTiming = false;
        state = 999;
      }
    break;}

    case 404:{
      drive.setSpeeds(100, 100);
     break;}

     case 405:{
      drive.setSpeeds(-100, -100);
     break;}

  }

  

  return state;
}