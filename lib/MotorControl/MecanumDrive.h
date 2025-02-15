#ifndef MECANUM_DRIVE_H
#define MECANUM_DRIVE_H

#include "motorControl.h"
#define RPM_CONVERT 9.549297

class MecanumDrive : public MotorControl
{
    public:
        MecanumDrive(int motors);
        using MotorControl::Init;
        using MotorControl::KeepAlive;
        void SetMotors(float angle, float xvel, float yvel);
        void SetMotorPower(int CAN_ID, double val);
        void SetMotorVelocity(int CAN_ID, double val);

    private:
        SparkMax motor1;
        SparkMax motor2;
        SparkMax motor3;
        SparkMax motor4;

        int FRONT_LEFT = 3;
        int FRONT_RIGHT = 4;
        int BACK_LEFT = 2;
        int BACK_RIGHT = 1;
};

#endif