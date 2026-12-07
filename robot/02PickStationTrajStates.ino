void PickStationTrajStates(){

  switch(state){
    // PICKING STATION TRAJECTORY

    case 4:{ // drive to picking station

      if (driveTrajectory.state == DriveTrajectory::IDLE) {
        driveTraj1PID.setGains(100.0f, 2.0f, 0.0);
        driveTraj2PID.setGains(100.0f, 2.0f, 0.0);
        driveTrajectory.reset();
        driveTrajectory.startStraight(172.0f, 0.01f);
      }

      driveTrajectory.update();

      if (driveTrajectory.state == DriveTrajectory::IDLE) {
        state = 999;                  // Advance to next robot state
      }
    break;}

    case 5:{ // rotate 90 deg

      if (driveTrajectory.state == DriveTrajectory::IDLE) {
        driveTraj1PID.setGains(200.0f, 4.0f, 0.0);
        driveTraj2PID.setGains(200.0f, 4.0f, 0.0);
        driveTrajectory.reset();
        driveTrajectory.startRotate(-PI/2.0f, 1.0f);
      }

      driveTrajectory.update();

      if (driveTrajectory.state == DriveTrajectory::IDLE) {
        state = 6;                  // Advance to next robot state
      }
    break;}

    case 6:{ // approach button

      if (driveTrajectory.state == DriveTrajectory::IDLE) {
        driveTraj1PID.setGains(200.0f, 2.0f, 0.0);
        driveTraj2PID.setGains(200.0f, 2.0f, 0.0);
        driveTrajectory.reset();
        driveTrajectory.startStraight(21.5f, 2.0f);
      }

      driveTrajectory.update();

      if (driveTrajectory.state == DriveTrajectory::IDLE) {
        state = 49;                  // Advance to next robot state
      }
    break;}
    

  }

}