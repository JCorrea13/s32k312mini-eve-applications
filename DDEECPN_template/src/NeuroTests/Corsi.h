/*
 * Corsi.h
 * This file contains functions to execute the CORSI test.
 */

#ifndef NEUROTESTS_CORSI_H_
#define NEUROTESTS_CORSI_H_

typedef struct
{
	uint8_t success;
	uint8_t error_count;
	uint8_t execution_time;
} corsi_result_t;

/**
 * This function initializes the CORSI test.
 */
void initCorsi(void);

/**
 * This function implements the state machine to execute the
 * CORSI test.
 *
 * @param level the level on which the test should be executed.
 * @returns a results structure with the execution results.
 */
corsi_result_t executeCorsi(uint8_t level);

#endif /* NEUROTESTS_CORSI_H_ */
