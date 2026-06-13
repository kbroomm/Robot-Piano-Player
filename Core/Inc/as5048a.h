#ifndef AS5048A_H
#define AS5048A_H

#include <stdint.h>
#include <stdbool.h>
#include "stm32f4xx.h"
#include "main.h"
#include "app_config.h"

#define AS5048A_REG_ANGLE       0x3FFFu
#define AS5048A_REG_NOP         0x0000u
#define AS5048A_RW_BIT          (1u << 14)
#define AS5048A_PARITY_BIT      (1u << 15)
#define AS5048A_RESOLUTION      16384
#define AS5048A_HALF_RESOLUTION 8192
#define AS5048A_ERROR_FLAG_BIT  0x4000u
#define AS5048A_ANGLE_MASK      0x3FFFu

#define LEAD SCREW_LEAD_M_PER_REV

/* Set to match populated AS5048A chips (each needs a CS line in Sensors[]). */
#define NUM_SENSORS 4
#define SENSOR_1    0
#define SENSOR_2    1
#define SENSOR_3    2
#define SENSOR_4    3

typedef struct {
    GPIO_TypeDef *cs_port;
    uint16_t      cs_pin;

    uint16_t Raw_Data;
    uint16_t sensor_Angle;
    uint8_t  Value_AGC;
    uint8_t  Status_Magnet;
    int32_t  rotations;
    int32_t  total_angle;
    float    position;
    float    filtered_position;
} AS5048A_TypeDef;

/**
 * Busy-waits for approximately the requested number of nanoseconds using DWT CYCCNT.
 * Requires DWT to be enabled (done in MX_SPI3_Init).
 *
 * @param ns    delay duration in nanoseconds
 */
static inline void delay_ns(uint32_t ns)
{
    const uint32_t ticks = (ns * (SystemCoreClock / 1000000U)) / 1000U;
    const uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < ticks) {
    }
}

extern volatile bool     position_ready;
extern volatile int16_t  debug_delta;
extern volatile uint16_t debug_old_angle;
extern volatile uint16_t debug_curr_angle;
extern volatile int32_t  debug_total_angle;
extern volatile uint8_t  debug_current_sensor;
extern volatile uint32_t debug_num_callbacks;

extern AS5048A_TypeDef Sensors[NUM_SENSORS];

void AS5048A_DMA_Start(void);
void AS5048A_TriggerRead(void);

#endif /* AS5048A_H */
