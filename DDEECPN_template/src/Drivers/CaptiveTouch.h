/*
 * CaptiveTouch.h
 * This file contains functions to work with a captive touch sensor.
 */

#ifndef DRIVERS_CAPTIVETOUCH_H_
#define DRIVERS_CAPTIVETOUCH_H_

typedef void (touchCallbackFunction)(void);

/**
 * This function initializes the captive touch sensor.
 */
void initCaptiveTouchSensor(void);

/**
 * This function sets the callback function for when a touch is detected.
 */
void setCallbackForTouch(touchCallbackFunction callback);

/**
 * This function sets the callback function for when a double touch is detected.
 */
void setCallbackForDoubleTouch(touchCallbackFunction callback);

#endif /* DRIVERS_CAPTIVETOUCH_H_ */
