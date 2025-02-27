#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE

#include <Arduino.h>
// #include <DabbleESP32.h> // https://github.com/STEMpedia/DabbleESP32
// #include <Dabble.h>
#include "KeyboardController.h"
#include "MecanumDrive.h"

// #define LED_BUILTIN 2

KeyboardController controller(1,2,3,4); 
// MecanumDrive motors(4);

// Write Frequency
uint32_t writeFreq = 2000;

//status LED!
const int BLINK_PERIOD = 200; //ms between blinks
bool ledState = 0;
uint32_t prevTimeLED = 0;


void setup()
{
  Serial.begin(115200);
  Serial.println("entered setup");
  // Dabble.begin("Robot 1"); //change the name inside the quotes, this will appear in your Bluetooth menu
  // Dabble.begin(9600);
  // analogWriteFrequency(writeFreq);
  canInit();
  controller.Init();
  // motors.Init();
  // motors.StopAll();

  // pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {

  //do some math to figure out how to drive each motor
  // Dabble.processInput();
  
  // float xRaw = GamePad.getXaxisData();
  // float yRaw = GamePad.getYaxisData();

  controller.Loop();
  // motors.KeepAlive(); 
  // motors.SetMotors(0,0.1,0);

  //handle blinking the ESP32's built-in LED
  // if (millis() > prevTimeLED + BLINK_PERIOD)
  // {
  //   digitalWrite(LED_BUILTIN, ledState);
  //   ledState = !ledState;
  //   prevTimeLED = millis();
  // }

  // delay(100);
}
