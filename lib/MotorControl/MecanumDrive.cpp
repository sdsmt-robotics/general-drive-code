#include "MecanumDrive.h"

// FIXME: fix constructor
MecanumDrive::MecanumDrive(int motors) : MotorControl(motors), motor1(1), motor2(2), motor3(3), motor4(4)
{
    motorArr[0] = &motor1;
    motorArr[1] = &motor2;
    motorArr[2] = &motor3;
    motorArr[3] = &motor4;
}

void MecanumDrive::SetMotors(float omega, float xvel, float yvel)
{
    float FL = 0, FR = 0, BL = 0, BR = 0;
    float L1 = 0.2794, L2 = 0.3937, r = 0.1016;
    float Ls = L1 + L2;
    float divisor = 150;

    FL = (1 / r) * (xvel - yvel - (Ls * omega)) * RPM_CONVERT;
    FR = (1 / r) * (xvel + yvel + (Ls * omega)) * RPM_CONVERT;
    BL = (1 / r) * (xvel + yvel - (Ls * omega)) * RPM_CONVERT;
    BR = (1 / r) * (xvel - yvel + (Ls * omega)) * RPM_CONVERT;


    SetMotorPower(FRONT_LEFT, FL/divisor);
    SetMotorPower(FRONT_RIGHT, FR/divisor);

    SetMotorPower(BACK_LEFT, BL/divisor);
    SetMotorPower(BACK_RIGHT, BR/divisor);
}

void MecanumDrive::SetMotorPower(int CAN_ID, double val)
{
    // Limits
    if(val > 0.6)
        val = 0.6;
    if (val < -0.6)
        val = -0.6;

    // set power
    motorArr[CAN_ID-1]->setPower(val);
}



/* Set velocity for motor in RPM */
void MecanumDrive::SetMotorVelocity(int CAN_ID, double val)
{
    motorArr[CAN_ID-1]->setPidSlot(0);

    //adjust incrementally
    // if(val > current_velocity)
    //     current_velocity += 50;
    // else if (val < current_velocity)
    //     current_velocity -= 50;
    
    // motorArr[CAN_ID-1]->setVelocity(current_velocity);
    motorArr[CAN_ID-1]->setVelocity(val);
}
