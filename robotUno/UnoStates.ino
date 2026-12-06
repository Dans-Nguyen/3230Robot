int UnoStates(int state){
  // UNO STATES
  switch (state) {

    case 1:{ // wait for block detection
      detectBlock.update();
      if(detectBlock.blockDetected()){
        state = 2;
      }
    break;}

    case 2:{ // process block

      if (!blockProcessTiming){
        blockProcessT = millis();
        blockProcessTiming = true;
      }

      detectBlock.update();

      if (millis() - blockProcessT > 500UL){ // wait .5 s
        bool colorIsListed = false;
        bool matchFound = false;

        // check if block is in activeOrder
        uint8_t blockColor = detectBlock.getColor();

        for (uint8_t i = 0; i < SerialCommsUno::MAX_ARRAY_SIZE; i++) {
          if (blockColor != 0 && blockColor == activeOrder[i]) {
            colorIsListed = true;
            break;
          }
        }
        

        if(colorIsListed && !detectBlock.isMagnet()){
          // Clear the first slot in aciveOrder matching color
          for (uint8_t i = 0; i < SerialCommsUno::MAX_ARRAY_SIZE; i++) {
            if (activeOrder[i] == detectBlock.getColor()) {
              activeOrder[i] = 0;
              matchFound = true;
              break;
            }
          }
          

          // keep block
          SerialUno.sendArray(activeOrder);
          state = 3;
        } else{

          // discard block only if there are orders left in activeOrder
          if (!orderIsEmpty()) {
            SerialUno.sendState((int)512);
          } else if () {
            // Send command to stop block dispenser
            SerialUno.sendState((int)514);

          }

          state = 3;
        }

      }

    break;}

    case 3:{ // wait for old block to leave detector
      // print order
      for (uint8_t i = 0; i < SerialCommsUno::MAX_ARRAY_SIZE; i++) {
        Serial.print(activeOrder[i]);
        Serial.print('\t');
      }
      Serial.println();
      
      detectBlock.update();

      if (!detectBlock.blockDetected()) {
        blockProcessTiming = false;
        state = 1;
      }
    break;}

  }

  return state;
}