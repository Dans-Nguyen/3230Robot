void StartStates(){
  switch(state){

    // RESETTING CASE
    case 0:{
      if (rackTrajectory.state == RackTrajectory::IDLE) {
        rackTrajectory.startHome(); // home
      }

      rackTrajectory.update();

      if (rackTrajectory.state == RackTrajectory::IDLE) {
        state = 999;
      }
    break;}

    // LEAVING STARTING AREA
    case 1:{
      lineFollow.start(100); // start line follow
      
      // extend rack
      if (rackTrajectory.state == RackTrajectory::IDLE) {
        rackTrajectory.setPosition(10.0, rackSpeed); // 10 cm at 5 cm/s
      }

      rackTrajectory.update();

      if(distSensorF.getDistCm() <= 36 && rackTrajectory.state == RackTrajectory::IDLE){
        // distance from wall and front sensor achieved, stop line following
        drive.stop();
        state = 2;
      }

    //Serial.println(distSensorF.getDistCm());
    break;}

    case 2:{ // turn 90 degrees

      if (driveTrajectory.state == DriveTrajectory::IDLE) {
        driveTraj1PID.setGains(200.0f, 4.0f, 0.0);
        driveTraj2PID.setGains(200.0f, 4.0f, 0.0);
        driveTrajectory.reset();
        driveTrajectory.startRotate(PI/2.0f, 0.75f); // 90 deg in x seconds
      }

      driveTrajectory.update();

      if (driveTrajectory.state == DriveTrajectory::IDLE) {
        state = 3;                  // Advance to next robot state
      }

    break;}

    case 3:{ // wall follow for some time
      // record time once 
      if (!wallFollowTiming) {
        wallFollowStartT = millis();
        wallFollowTiming = true;
      }
      
      //Serial.println(distSensorR.getDistCm());
      //Serial.println(wallFollowStartT);

      wallFollow.start(-100, 25.8f);
      
      if (millis() - wallFollowStartT >= 10000UL){ // stop after 10 s
        wallFollow.stop();
        state = 4;
        wallFollowTiming = false;

      }
    break;}
  }
}