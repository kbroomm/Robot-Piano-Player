#ifndef MAMA_H
#define MAMA_H

#include <stdint.h>

/**
 * One timed event in a finger song sequence.
 *
 * press: 0 = travel to next key position, 1 = solenoid key strike
 * duration: hold time in PID ticks (1 kHz, see DUR_WHOLE)
 */
typedef struct {
    uint8_t press;
    uint16_t duration;
    int16_t note;
    int16_t octave;
} Note_data;

/* note definitions */
#define NOTE_REST  -1
#define NOTE_C 0
#define NOTE_D 1
#define NOTE_E 2
#define NOTE_F 3
#define NOTE_G 4
#define NOTE_A 5
#define NOTE_B 6
#define NOTE_F_SHARP 7
#define NOTE_B_SHARP 8
#define NOTE_C_SHARP 9
#define NOTE_D_SHARP 10
#define NOTE_G_SHARP 11
#define NOTE_A_SHARP 12

/* Song timing: one whole note = DUR_WHOLE ticks at 1 kHz (TIM3 / 10). */
#define DUR_WHOLE       3000u
#define STACCATO_GAP_TICKS  75u

#define DUR_16TH        (DUR_WHOLE / 16u)
#define DUR_8TH         (DUR_WHOLE / 8u)
#define DUR_4TH         (DUR_WHOLE / 4u)
#define DUR_HALF        (DUR_WHOLE / 2u)
#define DUR_5_8TH       1875u
#define DUR_DOT_4TH     1125u
#define DUR_DOT_HALF    2250u
#define DUR_DOT_8TH     562u


extern const Note_data finger_1_song[];
extern const Note_data finger_3_song[];
extern const Note_data finger_2_song[];

extern const Note_data finger_1_hbd[];
extern const Note_data finger_2_hbd[];

extern const uint16_t finger_1_song_length;
extern const uint16_t finger_3_song_length;
extern const uint16_t finger_2_song_length;

extern const uint16_t finger_1_hbd_length;
extern const uint16_t finger_2_hbd_length;

#endif
