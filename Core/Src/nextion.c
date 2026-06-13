#include "nextion.h"
#include "uart_log.h"
#include <stdio.h>

#define NEXTION_TERM  "\xFF\xFF\xFF"

/**
 * Sends a Nextion component text assignment over the shared UART log queue.
 *
 * @param component_id    Nextion component name (e.g. "t0")
 *
 * @param text            string value to display
 */
void nextion_send_string(char *component_id, char *text)
{
    char buff[LOG_BUF_LEN];
    snprintf(buff, sizeof(buff), "%s.txt=\"%s\"" NEXTION_TERM, component_id, text);
    uart_log_print(buff);
}

/**
 * Shows the finger indicator for a given note and octave on the Nextion display.
 *
 * @param note      note index (0-6 for C-B)
 *
 * @param octave    octave number
 */
void nextion_finger_on(uint16_t note, uint16_t octave)
{
    char buff[LOG_BUF_LEN];
    snprintf(buff, sizeof(buff), "vis p%u%u,1" NEXTION_TERM, note, octave);
    uart_log_print(buff);
}

/**
 * Hides the finger indicator for a given note and octave on the Nextion display.
 *
 * @param note      note index (0-6 for C-B)
 *
 * @param octave    octave number
 */
void nextion_finger_off(uint16_t note, uint16_t octave)
{
    char buff[LOG_BUF_LEN];
    snprintf(buff, sizeof(buff), "vis p%u%u,0" NEXTION_TERM, note, octave);
    uart_log_print(buff);
}

/**
 * Switches the Nextion display to the main (home) page.
 */
void nextion_main_menu(void)
{
    uart_log_print("page page0" NEXTION_TERM);
}

/**
 * Switches the Nextion display to the playback page.
 */
void nextion_start_menu(void)
{
    uart_log_print("page page1" NEXTION_TERM);
}

/**
 * Updates the sheet-music picture index on the Nextion display.
 *
 * @param sheet_music_index     picture resource index for component p1
 */
void nextion_sheet_music(uint8_t sheet_music_index)
{
    char buff[LOG_BUF_LEN];
    snprintf(buff, sizeof(buff), "p1.pic=%u" NEXTION_TERM, sheet_music_index);
    uart_log_print(buff);
}
