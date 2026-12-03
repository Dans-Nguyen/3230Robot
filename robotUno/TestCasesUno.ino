int TestCasesUno(int state){
  // TEST CASES FOR UNO
  switch (state) {

    case 121 : { // Detect what color and if theres a magnet
      detectBlock.update();
      uint8_t blockColor = detectBlock.getColor();
      bool isMagnet = detectBlock.isMagnet();
      bool blockDetected = detectBlock.blockDetected();

      Serial.print(blockColor);
      Serial.print(isMagnet);
      Serial.println(blockDetected);

    break;}

    case 122: { // send state
      SerialUno.sendState((int)50);
      state = 0;
      break;
    }

    case 123: { // start mega
      SerialUno.sendState((int)1);
      state = 1;
    break;}

    case 124: { // test order array manipulation
      detectBlock.update();
      if (detectBlock.blockDetected()) {
        uint8_t blockColor = detectBlock.getColor();
        bool isMagnet = detectBlock.isMagnet();
        bool matchFound = false;

        // Clear the first slot matching this color.
        for (uint8_t i = 0; i < SerialCommsUno::MAX_ARRAY_SIZE; i++) {
          if (activeOrder[i] == blockColor) {
            activeOrder[i] = 0;
            matchFound = true;
            break;
          }
        }

        Serial.print(F("Color: "));
        Serial.print(blockColor);
        Serial.print(F(", magnet: "));
        Serial.print(isMagnet);
        Serial.print(F(", order: "));

        for (uint8_t i = 0; i < SerialCommsUno::MAX_ARRAY_SIZE; i++) {
          Serial.print(activeOrder[i]);
          Serial.print('\t');
        }
        Serial.println();

        state = 123; 
      }
    break;}
    
    case 125: { // test uno button
        Serial.println(button.state());

    break;}

    case 126: {
      SerialUno.sendArray(activeOrder);
    break;}
  
  }
  return state;
}