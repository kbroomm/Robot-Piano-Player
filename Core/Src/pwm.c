#include "pwm.h"
#include "app_config.h"
#include "as5048a.h"
#include "mama.h"

typedef struct {
    volatile uint32_t *fwd_ccr;
    volatile uint32_t *rev_ccr;
    GPIO_TypeDef      *fwd_port;
    uint16_t           fwd_pin;
    GPIO_TypeDef      *rev_port;
    uint16_t           rev_pin;
} MotorChannel_t;

/**
 * Maps logical finger index (1-5) to PWM compare registers and direction GPIO.
 * Finger 5 drives motor 2; fingers 1-4 drive motors 1, 4, 3, and 5 respectively.
 */
static const MotorChannel_t k_motor_channels[6] = {
    [0] = { NULL, NULL, NULL, 0, NULL, 0 },
    [1] = {
        &F12_pwm.Instance->forward_channel_135,
        &F12_pwm.Instance->reverse_channel_135,
        M1_FWD_OUT_GPIO_Port, M1_FWD_OUT_Pin,
        M1_REV_OUT_GPIO_Port, M1_REV_OUT_Pin,
    },
    [2] = {
        &F34_pwm.Instance->forward_channel_24,
        &F34_pwm.Instance->reverse_channel_24,
        M4_FWD_OUT_GPIO_Port, M4_FWD_OUT_Pin,
        M4_REV_OUT_GPIO_Port, M4_REV_OUT_Pin,
    },
    [3] = {
        &F34_pwm.Instance->forward_channel_135,
        &F34_pwm.Instance->reverse_channel_135,
        M3_FWD_OUT_GPIO_Port, M3_FWD_OUT_Pin,
        M3_REV_OUT_GPIO_Port, M3_REV_OUT_Pin,
    },
    [4] = {
        &F5_pwm.Instance->forward_channel_135,
        &F5_pwm.Instance->reverse_channel_135,
        M5_FWD_OUT_GPIO_Port, M5_FWD_OUT_Pin,
        M5_REV_OUT_GPIO_Port, M5_REV_OUT_Pin,
    },
    [5] = {
        &F12_pwm.Instance->forward_channel_24,
        &F12_pwm.Instance->reverse_channel_24,
        M2_FWD_OUT_GPIO_Port, M2_FWD_OUT_Pin,
        M2_REV_OUT_GPIO_Port, M2_REV_OUT_Pin,
    },
};

/**
 * Piano key index along the keyboard (in key-width units, measured from the left).
 * Position in meters is: -PIANO_KEY_WIDTH_M * index + (octave - 1) * KEYS_PER_OCTAVE * PIANO_KEY_WIDTH_M
 */
static const float k_note_key_index[] = {
    [NOTE_C]        = 31.0f,
    [NOTE_D]        = 30.0f,
    [NOTE_E]        = 29.0f,
    [NOTE_F]        = 28.0f,
    [NOTE_G]        = 27.0f,
    [NOTE_A]        = 26.0f,
    [NOTE_B]        = 25.0f,
    [NOTE_F_SHARP]  = 27.5f,
    [NOTE_B_SHARP]  = 25.5f,
    [NOTE_C_SHARP]  = 30.5f,
    [NOTE_D_SHARP]  = 29.5f,
    [NOTE_G_SHARP]  = 26.5f,
    [NOTE_A_SHARP]  = 25.5f,
};

/**
 * Applies PWM duty and direction GPIO for one motor channel.
 *
 * @param motor     pointer to the motor channel configuration
 *
 * @param forward   true for forward rotation, false for reverse
 *
 * @param percent   duty cycle as a fraction in [0.0, 1.0]
 */
static void apply_motor_drive(const MotorChannel_t *motor, bool forward, float percent)
{
    const uint32_t off_duty = PWM_PERIOD_COUNTS;
    const uint32_t on_duty  = (uint32_t)((float)PWM_PERIOD_COUNTS * (1.0f - percent));

    if (forward) {
        *motor->fwd_ccr = on_duty;
        *motor->rev_ccr = off_duty;
        HAL_GPIO_WritePin(motor->fwd_port, motor->fwd_pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(motor->rev_port, motor->rev_pin, GPIO_PIN_RESET);
    } else {
        *motor->fwd_ccr = off_duty;
        *motor->rev_ccr = on_duty;
        HAL_GPIO_WritePin(motor->rev_port, motor->rev_pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(motor->fwd_port, motor->fwd_pin, GPIO_PIN_RESET);
    }
}

/**
 * Brings one motor channel to a full-off (coast) state.
 *
 * @param motor     pointer to the motor channel configuration
 */
static void apply_motor_stop(const MotorChannel_t *motor)
{
    *motor->fwd_ccr = PWM_PERIOD_COUNTS;
    *motor->rev_ccr = PWM_PERIOD_COUNTS;
    HAL_GPIO_WritePin(motor->rev_port, motor->rev_pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(motor->fwd_port, motor->fwd_pin, GPIO_PIN_RESET);
}

/**
 * Drives one finger motor in the requested direction at the given duty cycle.
 *
 * @param direction     FORWARD or REVERSE
 *
 * @param percent       duty cycle as a fraction in [0.0, 1.0]
 *
 * @param finger        logical finger index (1-5)
 */
void move(bool direction, float percent, uint16_t finger)
{
    if (finger > 5u) {
        return;
    }

    const MotorChannel_t *motor = &k_motor_channels[finger];
    if (motor->fwd_ccr == NULL) {
        return;
    }

    apply_motor_drive(motor, direction, percent);
}

/**
 * Stops one finger motor by setting both PWM channels to full off.
 *
 * @param finger        logical finger index (1-5)
 */
void stop(uint16_t finger)
{
    if (finger > 5u) {
        return;
    }

    const MotorChannel_t *motor = &k_motor_channels[finger];
    if (motor->fwd_ccr == NULL) {
        return;
    }

    apply_motor_stop(motor);
}

/**
 * Homes fingers 1-3 by driving toward limit switches at a reduced speed.
 * Each motor stops independently when its reset switch is triggered.
 */
void home_position(void)
{
    move(FORWARD, HOME_SPEED_PERCENT, 1);
    move(FORWARD, HOME_SPEED_PERCENT, 2);
    move(FORWARD, HOME_SPEED_PERCENT, 3);

    while (HAL_GPIO_ReadPin(M1_RST_IN_GPIO_Port, M1_RST_IN_Pin) == GPIO_PIN_RESET
        || HAL_GPIO_ReadPin(M2_RST_IN_GPIO_Port, M2_RST_IN_Pin) == GPIO_PIN_RESET
        || HAL_GPIO_ReadPin(M3_RST_IN_GPIO_Port, M3_RST_IN_Pin) == GPIO_PIN_RESET) {

        if (HAL_GPIO_ReadPin(M1_RST_IN_GPIO_Port, M1_RST_IN_Pin) == GPIO_PIN_SET) {
            stop(1);
        }
        HAL_Delay(HOME_POLL_MS);

        if (HAL_GPIO_ReadPin(M2_RST_IN_GPIO_Port, M2_RST_IN_Pin) == GPIO_PIN_SET) {
            stop(2);
        }
        HAL_Delay(HOME_POLL_MS);

        if (HAL_GPIO_ReadPin(M3_RST_IN_GPIO_Port, M3_RST_IN_Pin) == GPIO_PIN_SET) {
            stop(3);
        }
        HAL_Delay(HOME_POLL_MS);
    }

    stop(1);
    stop(2);
    stop(3);
}

/**
 * Converts a musical note and octave into a linear position along the keyboard.
 *
 * @param note      note identifier (NOTE_C, NOTE_D, etc.)
 *
 * @param octave    octave number (1-5)
 *
 * @return          target position in meters along the screw axis
 */
float set_final_position(int16_t note, int16_t octave)
{
    if (note < 0 || note >= (int16_t)(sizeof(k_note_key_index) / sizeof(k_note_key_index[0]))) {
        return 0.0f;
    }

    const float key_index = k_note_key_index[note];
    if (key_index <= 0.0f) {
        return 0.0f;
    }

    float position = -PIANO_KEY_WIDTH_M * key_index;

    if (octave >= 2 && octave <= 5) {
        position += (float)(octave - 1) * (float)KEYS_PER_OCTAVE * PIANO_KEY_WIDTH_M;
    }

    return position;
}
