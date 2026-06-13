#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/**
 * Application-wide timing, mechanical, and control constants.
 * TIM3 runs at TIM3_IRQ_HZ; PID and song logic tick at PID_RATE_HZ.
 */

#define TIM3_IRQ_HZ                 10000u
#define PID_RATE_HZ                 1000u
#define PID_TICKS_PER_UPDATE        (TIM3_IRQ_HZ / PID_RATE_HZ)

#define PWM_ARR                     4199u
#define PWM_PERIOD_COUNTS           (PWM_ARR + 1u)

#define SCREW_LEAD_M_PER_REV        0.008f
#define PIANO_KEY_WIDTH_M           0.023f
#define KEYS_PER_OCTAVE             7u

#define PID_POSITION_TOLERANCE_M      0.003f
#define MOTOR_DIR_SETTLE_NS           100u
#define HOME_SPEED_PERCENT            0.2f
#define HOME_POLL_MS                  10u

#define AS5048A_CS_DELAY_NS           400u

#define SYSTEM_STABILIZE_MS           500u
#define UART_RX_BUFFER_LEN            128u

#define NUM_PLAYING_FINGERS           3u
#define PWM_MOTORS_WIRED              4u

#define SHEET_MUSIC_START_INDEX       9u
#define SHEET_MUSIC_UPDATE_TICKS      12000u

#define FINGER2_HOME_OFFSET_M         0.005f
#define FINGER3_HOME_OFFSET_M         0.016f

#endif /* APP_CONFIG_H */
