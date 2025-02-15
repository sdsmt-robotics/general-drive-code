// #define CUSTOM_SETTINGS
// #define INCLUDE_GAMEPAD_MODULE

#include <Arduino.h>
#include <DabbleESP32.h> // https://github.com/STEMpedia/DabbleESP32
#include "MecanumDrive.h"

#define LED_BUILTIN 2


// Write Frequency
uint32_t writeFreq = 2000;

//status LED!
const int BLINK_PERIOD = 200; //ms between blinks
bool ledState = 0;
uint32_t prevTimeLED = 0;

MecanumDrive motors(4);

void setup()
{
  Serial.begin(115200);
  Dabble.begin("Robot 1"); //change the name inside the quotes, this will appear in your Bluetooth menu
  
  // analogWriteFrequency(writeFreq);

  motors.Init();
  motors.StopAll();

  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {

  //do some math to figure out how to drive each motor
  Dabble.processInput();
  
  float xRaw = GamePad.getXaxisData();
  float yRaw = GamePad.getYaxisData();

  // TODO: check math
  float xvel = sqrt(xRaw*xRaw + yRaw*yRaw);
  float omega = atan(xRaw/yRaw);

  Serial.print("xvel: ");
  Serial.print(xvel, 2);
  Serial.print(", omega: ");
  Serial.println(omega,2);
  // motors.SetMotors(omega, xvel, 0);

  //handle blinking the ESP32's built-in LED
  if (millis() > prevTimeLED + BLINK_PERIOD)
  {
    digitalWrite(LED_BUILTIN, ledState);
    ledState = !ledState;
    prevTimeLED = millis();
  }

  delay(100);
}
