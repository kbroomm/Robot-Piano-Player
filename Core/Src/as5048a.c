#pragma GCC optimize("O3")

#include "as5048a.h"

#define AS5048A_ANGLE_CMD_U16  ((uint16_t)0xFFFFu)

static volatile uint16_t dma_tx[1] __attribute__((aligned(4)));
static volatile uint16_t dma_rx[1] __attribute__((aligned(4)));
static volatile uint16_t dma_old_angle[NUM_SENSORS];
static volatile bool dma_startup = true;
static volatile uint8_t current_sensor = 0;

volatile uint8_t  debug_current_sensor = 0;
volatile uint32_t debug_num_callbacks = 0;
volatile uint32_t dma_error_count = 0;
volatile uint32_t spi_error_code;

static const uint16_t read_angle_cmd = AS5048A_ANGLE_CMD_U16;
volatile bool spi_busy = false;

bool use_multiple_sensors = true;

AS5048A_TypeDef Sensors[NUM_SENSORS] = {
    {GPIOD, SNSR1_CS_Pin},
    {GPIOD, SNSR2_CS_Pin},
    {GPIOD, SNSR3_CS_Pin},
    {GPIOD, SNSR4_CS_Pin},
};

volatile bool position_ready = false;
volatile int16_t  debug_delta       = 0;
volatile uint16_t debug_old_angle   = 0;
volatile uint16_t debug_curr_angle  = 0;
volatile int32_t  debug_total_angle = 0;

/**
 * Unwraps a raw angle delta across the 14-bit encoder rollover boundary.
 *
 * @param delta     raw difference between consecutive angle readings
 *
 * @return          corrected signed delta in encoder counts
 */
static int16_t unwrap_angle_delta(int16_t delta)
{
    if (delta > AS5048A_HALF_RESOLUTION) {
        delta -= AS5048A_RESOLUTION;
    } else if (delta < -AS5048A_HALF_RESOLUTION) {
        delta += AS5048A_RESOLUTION;
    }
    return delta;
}

/**
 * Asserts chip-select, waits for setup time, and starts a single SPI DMA transfer.
 *
 * @param sensor_idx    index into Sensors[] for the target encoder
 *
 * @return              HAL_OK on success
 */
static HAL_StatusTypeDef start_sensor_transfer(uint8_t sensor_idx)
{
    dma_tx[0] = read_angle_cmd;
    HAL_GPIO_WritePin(Sensors[sensor_idx].cs_port, Sensors[sensor_idx].cs_pin, GPIO_PIN_RESET);
    delay_ns(AS5048A_CS_DELAY_NS);
    return HAL_SPI_TransmitReceive_DMA(&hspi3, (uint8_t *)dma_tx, (uint8_t *)dma_rx, 1);
}

/**
 * Initializes the DMA SPI chain and performs the first (discard) read on sensor 1.
 */
void AS5048A_DMA_Start(void)
{
    dma_startup    = true;
    spi_busy       = true;
    current_sensor = SENSOR_1;

    for (int i = 0; i < NUM_SENSORS; i++) {
        dma_old_angle[i] = 0xFFFFu;
        Sensors[i].total_angle = 0;
        Sensors[i].rotations = 0;
        Sensors[i].position = 0.0f;
    }

    start_sensor_transfer(SENSOR_1);
}

/**
 * Triggers a full round-robin read of all encoders. Called from the TIM3 ISR.
 * Returns immediately if a previous transfer is still in progress.
 */
void AS5048A_TriggerRead(void)
{
    if (spi_busy) {
        return;
    }

    if (HAL_SPI_GetState(&hspi3) != HAL_SPI_STATE_READY) {
        HAL_SPI_Abort_IT(&hspi3);
        return;
    }

    spi_busy = true;
    current_sensor = SENSOR_1;

    if (start_sensor_transfer(current_sensor) != HAL_OK) {
        HAL_GPIO_WritePin(Sensors[current_sensor].cs_port,
                          Sensors[current_sensor].cs_pin, GPIO_PIN_SET);
        spi_busy = false;
    }
}

void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance != SPI3) {
        return;
    }

    debug_num_callbacks++;

    HAL_GPIO_WritePin(Sensors[current_sensor].cs_port,
                      Sensors[current_sensor].cs_pin,
                      GPIO_PIN_SET);

    const uint16_t raw_rx = dma_rx[0];

    if (raw_rx & AS5048A_ERROR_FLAG_BIT) {
        dma_error_count++;
    } else {
        const uint16_t current_angle = raw_rx & AS5048A_ANGLE_MASK;

        if (dma_startup) {
            dma_old_angle[current_sensor] = current_angle;
        } else {
            int16_t delta = (int16_t)(current_angle - dma_old_angle[current_sensor]);
            delta = unwrap_angle_delta(delta);

            dma_old_angle[current_sensor] = current_angle;
            Sensors[current_sensor].total_angle += delta;
            Sensors[current_sensor].Raw_Data = current_angle;
        }
    }

    debug_current_sensor = current_sensor;

    if (current_sensor < (NUM_SENSORS - 1u) && use_multiple_sensors) {
        current_sensor++;

        HAL_GPIO_WritePin(Sensors[current_sensor].cs_port,
                          Sensors[current_sensor].cs_pin,
                          GPIO_PIN_RESET);
        delay_ns(AS5048A_CS_DELAY_NS);

        if (HAL_SPI_TransmitReceive_DMA(&hspi3, (uint8_t *)dma_tx, (uint8_t *)dma_rx, 1) != HAL_OK) {
            HAL_GPIO_WritePin(Sensors[current_sensor].cs_port,
                              Sensors[current_sensor].cs_pin, GPIO_PIN_SET);
            current_sensor = SENSOR_1;
            spi_busy = false;
            dma_error_count++;
        }
    } else {
        if (dma_startup) {
            dma_startup = false;
        }
        current_sensor = SENSOR_1;
        position_ready = true;
        spi_busy = false;
        debug_total_angle = Sensors[0].total_angle;
    }
}

void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance != SPI3) {
        return;
    }

    HAL_GPIO_WritePin(Sensors[current_sensor].cs_port,
                      Sensors[current_sensor].cs_pin, GPIO_PIN_SET);
    current_sensor = SENSOR_1;
    position_ready = false;
    spi_busy = false;
    spi_error_code = hspi->ErrorCode;
}

void HAL_SPI_AbortCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance != SPI3) {
        return;
    }

    spi_busy = false;
}
