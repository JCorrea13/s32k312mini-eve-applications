/*
 * TouchState.h
 * This file contains functions to enable and subscribe to touch events.
 */

#ifndef SMM_TOUCHSTATE_H_
#define SMM_TOUCHSTATE_H_

typedef void (touchCallbackFunction)(uint8_t side, uint8_t touchType);

/**
 * This function enable monitoring touch events.
 */
void enableTouchMonitoring(void);

/**
 * This functions sets a callback for touch events.
 *
 * @param callback the function to be called when there is a touch event.
 * The callback function should accept the following parameters:
 * 		1. side a valid integer value from 1 to 6 representing the side of the cube that was touched.
 * 		2. touchType a valid integer value from 1 to 2 where 1 represents a single touch and 2 a double touch.
 */
void setCallbackForTouchEvetns(touchCallbackFunction callback);

#endif /* SMM_TOUCHSTATE_H_ */
