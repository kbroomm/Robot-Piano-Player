#ifndef SONG_SEQUENCER_H
#define SONG_SEQUENCER_H

#include <stdbool.h>
#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "mama.h"

/**
 * Runtime state for one finger's song playback.
 *
 * press field in Note_data:
 *   0 = travel to the next note position (motor move)
 *   1 = strike the key (solenoid pulse)
 */
typedef struct {
    uint8_t           sensor_idx;
    const Note_data  *song;
    uint16_t          song_length;
    volatile uint16_t *index;
    volatile uint32_t *elapsed_ticks;
    volatile bool    *active;
    volatile float   *pid_error;
    GPIO_TypeDef     *solenoid_port;
    uint16_t          solenoid_pin;
} FingerSequencer_t;

/**
 * Advances one finger through its note sequence for a single PID tick.
 *
 * @param seq   pointer to the finger sequencer state (must not be NULL)
 */
void finger_sequencer_step(const FingerSequencer_t *seq);

/**
 * Resets a finger sequencer to the first note.
 *
 * @param index         pointer to the current note index
 *
 * @param elapsed_ticks pointer to the elapsed tick counter for the current note
 */
void finger_sequencer_reset(volatile uint16_t *index, volatile uint32_t *elapsed_ticks);

#endif /* SONG_SEQUENCER_H */
