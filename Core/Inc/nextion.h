#ifndef NEXTION_H
#define NEXTION_H

#include <stdint.h>

void nextion_send_string(char *component_id, char *text);
void nextion_finger_on(uint16_t note, uint16_t octave);
void nextion_finger_off(uint16_t note, uint16_t octave);
void nextion_main_menu(void);
void nextion_start_menu(void);
void nextion_sheet_music(uint8_t sheet_music_index);

#endif /* NEXTION_H */
