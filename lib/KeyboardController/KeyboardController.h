#include "MecanumDrive.h"
#include "MotorControl.h"

class KeyboardController
{
private:
    float xvel, yvel = 0;
    float angle = 0;         

    MecanumDrive motors;
public:
    KeyboardController(int frontLeftCanID, int frontRightCanID, int backLeftCanID, int backRightCanID);
    ~KeyboardController() {}

    void Init();
    void Loop();
};

// KeyboardController::KeyboardController(int frontLeftCanID, int frontRightCanID, int backLeftCanID, int backRightCanID) : motors(frontLeftCanID, frontRightCanID, backLeftCanID, backRightCanID)
KeyboardController::KeyboardController(int frontLeftCanID, int frontRightCanID, int backLeftCanID, int backRightCanID) : motors(4)
{
}

inline void KeyboardController::Init()
{
    motors.Init();
}

inline void KeyboardController::Loop()
{
    static unsigned long long last = millis();
    
    if (Serial.available())
    {        
        byte incomingByte = Serial.read();
        
        switch (incomingByte)
        {
        case 'a':
            angle += 0.1;
            break;
        case 'd':
            angle -= 0.1;
            break;
        case 'w':
            xvel += 0.1;
            break;
        case 's':
            xvel -= 0.1;
            break;
        case 'q':
            yvel += 0.1;
            break;
        case 'e':
            yvel -= 0.1;
            break;
        case ' ':
            xvel = 0;
            yvel = 0;
            angle = 0;
            break;
        
        default:
            break;
        }
    }

    motors.KeepAlive();
    if (millis() - last > 30)
    {

        motors.SetMotors(angle, xvel, yvel);
        Serial.print("Set motors: ");
        Serial.print(angle);
        Serial.print(", ");
        Serial.print(xvel);
        Serial.print(", ");
        Serial.println(yvel);

        last = millis();
    }
}
