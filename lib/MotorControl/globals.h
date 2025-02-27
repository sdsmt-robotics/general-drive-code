/**
 * @file globals.h
 * 
 * Definitions of various pins and constants to be used across ENVs.
 * 
 */
#ifndef __DRIVE_GLOBALS__
#define __DRIVE_GLOBALS__

#ifdef ESP32
    // CAN Bus pins
    #define CAN_INT_PIN 9
    #define CAN_CS_PIN 5

#else
    // CAN Bus pins
    #define CAN_INT_PIN 9
    #define CAN_CS_PIN 8

#endif



#endif