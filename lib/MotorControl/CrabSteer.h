#pragma once
#include "motorControl.h"

#ifndef CRAB_STEER_H
#define CRAB_STEER_H

#define FRONT_RIGHT 1
#define FRONT_LEFT  2
#define BACK_LEFT   3
#define BACK_RIGHT  4
#define BACK_STEER  5
#define FRONT_STEER 6

// Calculated drive values for controlling the bot
struct DriveVals {
float rackPos; // Rack position in inches
float leftVel; // Left drive velocity
float rightVel; // Right drive velocity
float leftAngle; // Left wheel angle (in degrees)
float rightAngle; // Right wheel angle (in degrees)
};


class CrabSteer : public MotorControl
{
    public:
        CrabSteer(int motors);

        void SetMotorPercent(int CAN_ID, double val);
        void SetMotorVelocity(int CAN_ID, double val);
        void SetDriveMotorVelocity(double val);
        void StopMotor(int CAN_ID);
        //void StopAll();
        void SetMotorPosition(int CAN_ID, double val);
        //void KeepAlive();
        void SetMotors(std::string control_str);
        void SetAngle(double val);
        DriveVals calcDriveVals(float steerAngle, float velocity);
        void setMotors(float angle, float velocity);

    private:
        SparkMax motor1;
        SparkMax motor2;
        SparkMax motor3;
        SparkMax motor4;
        SparkMax motor5;
        SparkMax motor6;
        //SparkMax *motorArr[6];

        double range;
        double front_range = 0.95; //1.8-2.75
        double front_max = 2.75;    //3.05
        double front_mid = 2.1;     //2.65
        double front_min = 1.8;     //2.1
        double back_range = 0.85; //0.3-1.15?
        double back_max = 1.15;     //1.55
        double back_mid = 0.6;//?   //1.15
        double back_min = 0.3;      //0.7

         

    // Data point for interpolating
    struct DriveInterpVal {
    float steerAngle; // Desired steering angle
    float velRatioRight;  // Ratio for the right velocity
    float velRatioLeft;  // Ratio for the left velocity
    float rackPos;  // Rack position in inches
    float rightAngle;  // Right wheel steer angle
    float leftAngle;  // Left wheel steer angle
    };

    // Some generated interpolation points.
    const DriveInterpVal driveInterPts[41] = {
    {0, 1, 1, 0, 0, 0},
    {1, 1.00830, 0.99170, 0.03533, 0.9836735, 1.0168775},
    {2, 1.01659, 0.98341, 0.07065, 1.967347, 2.033755},
    {3, 1.02488, 0.97512, 0.10595, 2.927104, 3.076616},
    {4, 1.03317, 0.96684, 0.14122, 3.871397, 4.137425},
    {5, 1.04144, 0.95857, 0.17644, 4.800556, 5.216686},
    {6, 1.04971, 0.95032, 0.21161, 5.714889, 6.314931},
    {7, 1.05797, 0.94208, 0.24671, 6.61468, 7.432721},
    {8, 1.06622, 0.93387, 0.28173, 7.500193, 8.570644},
    {9, 1.07446, 0.92568, 0.31666, 8.371667, 9.729325},
    {10, 1.08269, 0.91753, 0.35149, 9.22932, 10.90942},
    {11, 1.09091, 0.90941, 0.38620, 10.07335, 12.11161},
    {12, 1.09912, 0.90133, 0.42078, 10.90392, 13.33664},
    {13, 1.10732, 0.89330, 0.45522, 11.72119, 14.58526},
    {14, 1.11551, 0.88532, 0.48950, 12.52527, 15.85829},
    {15, 1.12371, 0.87740, 0.52361, 13.31628, 17.15658},
    {16, 1.13190, 0.86954, 0.55752, 14.09427, 18.48103},
    {17, 1.14009, 0.86176, 0.59123, 14.85931, 19.83259},
    {18, 1.14829, 0.85405, 0.62472, 15.6114, 21.21226},
    {19, 1.15649, 0.84643, 0.65796, 16.35053, 22.62113},
    {20, 1.16472, 0.83891, 0.69094, 17.07667, 24.06031},
    {21, 1.17296, 0.83148, 0.72363, 17.78974, 25.53103},
    {22, 1.18123, 0.82417, 0.75601, 18.48962, 27.03455},
    {23, 1.18954, 0.81697, 0.78806, 19.17616, 28.57226},
    {24, 1.19789, 0.80991, 0.81975, 19.84917, 30.14563},
    {25, 1.20629, 0.80299, 0.85105, 20.50841, 31.75625},
    {26, 1.21477, 0.79622, 0.88192, 21.15357, 33.40582},
    {27, 1.22332, 0.78962, 0.91235, 21.78431, 35.09622},
    {28, 1.23197, 0.78319, 0.94227, 22.40021, 36.82945},
    {29, 1.24074, 0.77696, 0.97167, 23.00077, 38.60775},
    {30, 1.24964, 0.77093, 1.00048, 23.58541, 40.43356},
    {31, 1.25870, 0.76513, 1.02866, 24.15346, 42.30962},
    {32, 1.26796, 0.75957, 1.05615, 24.70411, 44.23899},
    {33, 1.27743, 0.75428, 1.08288, 25.23643, 46.22512},
    {34, 1.28717, 0.74927, 1.10879, 25.74933, 48.27198},
    {35, 1.29723, 0.74458, 1.13379, 26.2415, 50.38416},
    {36, 1.30765, 0.74022, 1.15777, 26.71139, 52.56706},
    {37, 1.31852, 0.73624, 1.18064, 27.15713, 54.82711},
    {38, 1.32992, 0.73267, 1.20225, 27.57647, 57.17214},
    {39, 1.34196, 0.72955, 1.22243, 27.96659, 59.61184},
    {40, 1.35479, 0.72694, 1.24100, 28.32396, 62.15855}
    };

    unsigned NUM_DRIVE_INTERP_PTS = sizeof(driveInterPts) / sizeof(*driveInterPts);
/*
*   not very accurate
*   back steering
*       max:    3.1
*       mid:    2.6
*       min:    2.1
*   front steering
*       max:    1.65
*       mid:    1.25
*       min:    0.7
*/

        float current_velocity = 0;

        SPIClass canSPI;
};

#endif