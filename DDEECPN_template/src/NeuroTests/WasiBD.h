/*
 * WasiBD.h
 * This file contains functions to execute the WASI BD test.
 */

#ifndef NEUROTESTS_WASIBD_H_
#define NEUROTESTS_WASIBD_H_

typedef struct
{
	uint8_t success;
	uint8_t error_count;
	uint8_t execution_time;
} wasibd_result_t;

/**
 * This function initializes the WASI BD test.
 */
void initWasiBd(void);

/**
 * This function implements the state machine to execute
 * the WASI BD test.
 *
 * @param level the level on which the test should be executed.
 * @returns a results structure with the execution results.
 */
wasibd_result_t executeWasiBd(uint8_t level);

#endif /* NEUROTESTS_WASIBD_H_ */
