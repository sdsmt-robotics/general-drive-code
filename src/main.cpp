#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE
#include <Arduino.h>
#include <DabbleESP32.h> // https://github.com/STEMpedia/DabbleESP32
#include "MecanumDrive.h"

//status LED!
const int BLINK_PERIOD = 200; //ms between blinks
bool ledState = 0;
uint32_t prevTimeLED = 0;

#define LED_BUILTIN 2

void setup()
{
  Serial.begin(115200);
  Dabble.begin("Robot 1"); //change the name inside the quotes, this will appear in your Bluetooth menu
  

  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {

  //do some math to figure out how to drive each motor
  Dabble.processInput();
  
  float xRaw = GamePad.getXaxisData();
  float yRaw = GamePad.getYaxisData();


  //handle blinking the ESP32's built-in LED
  if (millis() > prevTimeLED + BLINK_PERIOD)
  {
    digitalWrite(LED_BUILTIN, ledState);
    ledState = !ledState;
    prevTimeLED = millis();
  }

}
