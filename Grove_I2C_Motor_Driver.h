#ifndef GROVE_I2C_MOTOR_DRIVER_H
#define GROVE_I2C_MOTOR_DRIVER_H
#include <Arduino.h>
#include <Wire.h>
#define MOTOR1 1
#define MOTOR2 2
#define MotorSpeedSet     0x82
#define PWMFrequenceSet   0x84
#define DirectionSet      0xAA
#define Nothing           0x01
#define BothClockWise     0x0A
#define BothAntiClockWise 0x05
#define M1CWM2ACW         0x06
#define M1ACWM2CW         0x09
class I2CMotorDriver { public:   void begin(uint8_t addr = 0x0F) {
    _addr = addr;
    Wire.begin();
    Wire.beginTransmission(_addr);
    Wire.write(PWMFrequenceSet);
    Wire.write(0x02);
    Wire.write(0x02);
    Wire.endTransmission();
    _dir1 = 1; _dir2 = 1; _spd1 = 0; _spd2 = 0;
    sendDirection();
sendSpeed();
  }
  void speed(uint8_t motor, int value) {     if (value > 100) value = 100;
if (value < -100) value = -100;
    uint8_t duty = (uint8_t)((uint16_t)(value <
0 ? -value : value) * 255 / 100);
if (motor == MOTOR1) {
      _dir1 = (value >= 0) ? 1 : -1;
      _spd1 = duty;
    } else {
      _dir2 = (value >= 0) ? 1 : -1;
      _spd2 = duty;
    }
    sendDirection();
sendSpeed();
  }
  void stop(uint8_t motor) { speed(motor, 0); }  private:   uint8_t _addr = 0x0F;
int8_t  _dir1 = 1, _dir2 = 1;
uint8_t _spd1 = 0, _spd2 = 0;
  void sendDirection() {     uint8_t d = BothClockWise;
    if (_dir1 > 0 && _dir2 > 0)      d =
BothClockWise;
    else if (_dir1 > 0 && _dir2 < 0) d =
M1CWM2ACW;
    else if (_dir1 < 0 && _dir2 > 0) d =
M1ACWM2CW;
    else                             d =
BothAntiClockWise;
    Wire.beginTransmission(_addr);
    Wire.write(DirectionSet);
    Wire.write(d);
    Wire.write(Nothing);
    Wire.endTransmission();
  }
  void sendSpeed() {
    Wire.beginTransmission(_addr);
    Wire.write(MotorSpeedSet);
    Wire.write(_spd1);
    Wire.write(_spd2);
    Wire.endTransmission();
  }
};
static I2CMotorDriver Motor;
#endif