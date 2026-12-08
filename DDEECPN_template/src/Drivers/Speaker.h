/*
 * Speaker.h
 * This file contains functions to work with a speaker.
 */

#ifndef DRIVERS_SPEAKER_H_
#define DRIVERS_SPEAKER_H_

/**
 * This function initializes the speaker.
 */
void initSpeaker(void);

/**
 * This function plays an audio.
 *
 * @param audio a pointer the audio to be played.
 * @param size the size of the audio to be played.
 */
void play(const uint8_t audio, const uint8_t size);

#endif /* DRIVERS_SPEAKER_H_ */
