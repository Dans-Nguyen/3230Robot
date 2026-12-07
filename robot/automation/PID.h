/*
PID class for certain automated tasks.

PID object is created with desired PID gains. Object is continuously updated
with a target value and a measured value to compute error over time.

Classes that use this are:
LineFollow
WallFollow
DriveTrajectory
RackTrajectory

*/

#ifndef PID_H
#define PID_H

class PID {
  public:
    PID(float kp, float ki, float kd)
    : _kp(kp), _ki(ki), _kd(kd),
      _P(0), _I(0), _D(0),
      _error(0),
      _integral(0), _derivative(0),
      _t(0), _tOld(0), _dt(0) {}

    // Call continuously
    float update(float targetVal, float measVal, float targetValDer = 0) {
      _t = micros();

      // Establish starting time on first call
      if (_tOld == 0) {
        _tOld = _t;
        _prevMeasVal = measVal;   // Required
        _derivativef = 0.0f;
        return 0;
}

      _dt = (_t - _tOld) / 1000000.0f; // seconds
      if (_dt <= 0) return _P + _I + _D;

      _error = targetVal - measVal;

      // P term
      _P = _kp*_error;

      // I term
      _integral += _error * _dt;
      _integral = constrain(_integral, -400, 400);
      _I = _ki * _integral;

      // D term
      _derivative = (measVal - _prevMeasVal) / _dt;
      //_derivativef = _alpha*_derivative + (1-_alpha)*_derivativef;
      _derivativef = _derivative;
      _D = _kd * (0 - _derivativef);

      _tOld = _t;

      _prevMeasVal = measVal;

      return _P + _I + _D;
    }

    void setGains(float kp, float ki, float kd){
      _kp = kp;
      _ki = ki;
      _kd = kd;
    }

    void reset() {
      _P = 0.0f;
      _I = 0.0f;
      _D = 0.0f;

      _error = 0.0f;
      _prevMeasVal = 0.0f;

      _integral = 0.0f;

      _dt = 0.0f;
      _tOld = 0;
    }

  private:
    float _kp, _ki, _kd; // PID gains
    float _P, _I, _D;    // PID terms
    float _error;
    float _integral;
    float _derivative;
    float _derivativef = 0;

    float _prevMeasVal;

    float _alpha = 1.0f;

    // time variables
    unsigned long _t, _tOld = 0; 
    float _dt = 0;  

};

#endif