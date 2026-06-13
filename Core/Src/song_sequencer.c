#include "song_sequencer.h"
#include "app_config.h"
#include "as5048a.h"
#include "pwm.h"

#define SOLENOID_RELEASE_TICKS  50u

/**
 * Handles a travel event (press == 0): command the next key position and
 * advance once the PID error is within tolerance and the duration has elapsed.
 *
 * @param seq   pointer to the finger sequencer state
 */
static void handle_travel_event(const FingerSequencer_t *seq)
{
    const uint16_t idx = *seq->index;
    const Note_data *event = &seq->song[idx];

    if ((uint16_t)(idx + 1u) < seq->song_length) {
        const Note_data *next = &seq->song[idx + 1u];
        extern volatile float set_position[];
        set_position[seq->sensor_idx] = set_final_position(next->note, next->octave);

        if ((*seq->elapsed_ticks > event->duration)
            && (*seq->pid_error < PID_POSITION_TOLERANCE_M)) {
            *seq->elapsed_ticks = 0u;
            (*seq->index)++;
        }
    } else if (*seq->elapsed_ticks > event->duration) {
        *seq->active = false;
        *seq->elapsed_ticks = 0u;
    }
}

/**
 * Handles a key-strike event (press == 1): energize the solenoid for the note
 * duration, release it briefly, then advance to the next event.
 *
 * @param seq   pointer to the finger sequencer state
 */
static void handle_strike_event(const FingerSequencer_t *seq)
{
    const uint16_t idx = *seq->index;
    const Note_data *event = &seq->song[idx];
    const uint32_t elapsed = *seq->elapsed_ticks;
    const uint32_t release_end = event->duration + SOLENOID_RELEASE_TICKS;

    if (elapsed <= event->duration) {
        HAL_GPIO_WritePin(seq->solenoid_port, seq->solenoid_pin, GPIO_PIN_SET);
    } else if (elapsed <= release_end) {
        HAL_GPIO_WritePin(seq->solenoid_port, seq->solenoid_pin, GPIO_PIN_RESET);
    } else {
        if ((uint16_t)(idx + 1u) < seq->song_length) {
            (*seq->index)++;
        } else {
            *seq->active = false;
        }
        *seq->elapsed_ticks = 0u;
    }
}

void finger_sequencer_step(const FingerSequencer_t *seq)
{
    if (seq == NULL || !(*seq->active)) {
        return;
    }

    const Note_data *event = &seq->song[*seq->index];
    if (event->press == 0u) {
        handle_travel_event(seq);
    } else if (event->press == 1u) {
        handle_strike_event(seq);
    }
}

void finger_sequencer_reset(volatile uint16_t *index, volatile uint32_t *elapsed_ticks)
{
    *index = 0u;
    *elapsed_ticks = 0u;
}
