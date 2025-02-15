#include "CrabSteer.h"
#include <SPI.h>

CrabSteer::CrabSteer(int motors) : MotorControl(motors), motor1(1), motor2(2), motor3(3), motor4(4), motor5(5), motor6(6)
{
    motorArr[0] = &motor1;
    motorArr[1] = &motor2;
    motorArr[2] = &motor3;
    motorArr[3] = &motor4;
    motorArr[4] = &motor5;
    motorArr[5] = &motor6;
}

/* Adjust a single motor's output */
void CrabSteer::SetMotorPercent(int CAN_ID, double val)
{
    if(CAN_ID < 3)
        val = -val;
    motorArr[CAN_ID-1]->setPower(val);
}

/* Set velocity for motor in RPM */
void CrabSteer::SetMotorVelocity(int CAN_ID, double val)
{
    motorArr[CAN_ID-1]->setPidSlot(0);

    //adjust incrementally
    if(val > current_velocity)
        current_velocity += 50;
    else if (val < current_velocity)
        current_velocity -= 50;
    
    if(CAN_ID == 1 || CAN_ID == 4)
        motorArr[CAN_ID-1]->setVelocity(-current_velocity);
    else if (CAN_ID == 2 || CAN_ID == 3)
        motorArr[CAN_ID-1]->setVelocity(current_velocity);
}

void CrabSteer::SetDriveMotorVelocity(double val)
{
    //if(val > current_velocity)
    //    current_velocity += 100;
    //else if (val < current_velocity)
    //    current_velocity -= 100;

    for(int i=1; i<=4; i++)
        //SetMotorVelocity(i, current_velocity);
	SetMotorVelocity(i, val);
}

//number of rotations
void CrabSteer::SetMotorPosition(int CAN_ID, double val)
{
    motorArr[CAN_ID-1]->setPidSlot(0);
    motorArr[CAN_ID-1]->setPosition(val);
}

void CrabSteer::SetAngle(double val)
{
    // turn front one direction and back another
    // double angle_to_back = 0.0125*val+2.7;
    // double angle_to_front = -0.0119*val + 1.25;
    double angle_to_front = -0.00003 - 0.0113 * val + 1.25;
    double angle_to_back = -0.00006 * val * val + 0.0125 * val + 2.7;

    SetMotorPosition(BACK_STEER, angle_to_back);
    SetMotorPosition(FRONT_STEER, angle_to_front);
}

// s
void CrabSteer::StopMotor(int CAN_ID)
{
    current_velocity = 0;
    SetMotorPercent(CAN_ID, 0.0);
}


// Interpolate given the values
inline float interpVal(float xp, float x0, float x1, float y0, float y1)
{
    return y0 + ((y1-y0)/(x1-x0)) * (xp - x0);   
}

void CrabSteer::setMotors(float angle, float velocity)
{
    DriveVals writeVal;
    writeVal = calcDriveVals(angle, velocity);
    SetMotorVelocity(3, writeVal.rightVel);
    SetMotorVelocity(4, writeVal.leftVel);
    //double angle_to_back = -0.00006 * val * val + 0.0125 * val + 2.7;
    // SetMotorPosition(5, angle_to_back);

    //writeVal = calcDriveVals(angle, velocity);
    SetMotorVelocity(1, writeVal.leftVel);
    SetMotorVelocity(2, writeVal.rightVel);
    // double angle_to_front = -0.00003 - 0.0113 * val + 1.25;
    // SetMotorPosition(6, angle_to_front);
    SetAngle(angle);
}

/**
 * Calculate drive stuff. 
 * 
 * @param steerAngle - The desired steering angle in degrees. 
 * @param velocity - The desired drive velocity (in whatever units). 
 * 
 * @returns DriveVals struct with the calculated drive values. Velocity is in same units as what was passed in. 
 */
DriveVals CrabSteer::calcDriveVals(float steerAngle, float velocity)
{
    DriveVals vals = {0};
    
    // Iterate through interpolation data to find the correct set
    int idx = 0;
    float absSteerAngle = abs(steerAngle);
    while (driveInterPts[idx+1].steerAngle < absSteerAngle && idx < NUM_DRIVE_INTERP_PTS-2)
    {
        idx++;
    }
    
    // Interpolate to get values
    vals.rackPos = interpVal(absSteerAngle, driveInterPts[idx].steerAngle, driveInterPts[idx+1].steerAngle, driveInterPts[idx].rackPos, driveInterPts[idx+1].rackPos);
    vals.leftVel = interpVal(absSteerAngle, driveInterPts[idx].steerAngle, driveInterPts[idx+1].steerAngle, driveInterPts[idx].velRatioLeft, driveInterPts[idx+1].velRatioLeft) * velocity;
    vals.rightVel = interpVal(absSteerAngle, driveInterPts[idx].steerAngle, driveInterPts[idx+1].steerAngle, driveInterPts[idx].velRatioRight, driveInterPts[idx+1].velRatioRight) * velocity;
    vals.leftAngle = interpVal(absSteerAngle, driveInterPts[idx].steerAngle, driveInterPts[idx+1].steerAngle, driveInterPts[idx].leftAngle, driveInterPts[idx+1].leftAngle);
    vals.rightAngle = interpVal(absSteerAngle, driveInterPts[idx].steerAngle, driveInterPts[idx+1].steerAngle, driveInterPts[idx].rightAngle, driveInterPts[idx+1].rightAngle);
    
    // Invert if needed
    if (steerAngle < 0)
    {
        // Steer in opposite direction
        vals.rackPos = -vals.rackPos;
        
        // Swap wheel velocities
        float tmp = vals.leftVel;
        vals.leftVel = vals.rightVel;
        vals.rightVel = tmp;
        
        // Swap and invert wheel angles
        tmp = vals.leftAngle;
        vals.leftAngle = -vals.rightAngle;
        vals.rightAngle = -tmp;
    }
    
    return vals;
}
