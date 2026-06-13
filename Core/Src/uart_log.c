#include "uart_log.h"
#include <string.h>

static UART_HandleTypeDef *_huart;
static char queue[LOG_QUEUE_SIZE][LOG_BUF_LEN];
static volatile uint8_t q_head = 0;
static volatile uint8_t q_tail = 0;
static volatile bool tx_busy   = false;

/**
 * Binds the UART log module to the HAL UART handle used for DMA transmit.
 *
 * @param huart     pointer to the USART handle (typically USART2)
 */
void uart_log_init(UART_HandleTypeDef *huart)
{
    _huart = huart;
}

/**
 * Enqueues a null-terminated string for non-blocking DMA transmission.
 * Drops the message silently if the queue is full.
 *
 * @param str       message to send
 */
void uart_log_print(const char *str)
{
    const uint8_t next = (uint8_t)((q_head + 1u) % LOG_QUEUE_SIZE);
    if (next == q_tail) {
        return;
    }

    strncpy(queue[q_head], str, LOG_BUF_LEN - 1u);
    queue[q_head][LOG_BUF_LEN - 1u] = '\0';
    q_head = next;
}

/**
 * Starts the next queued DMA transmit if the UART is idle.
 * Call from the main loop on every iteration.
 */
void uart_log_tick(void)
{
    if (tx_busy || q_head == q_tail) {
        return;
    }

    tx_busy = true;
    HAL_UART_Transmit_DMA(_huart, (uint8_t *)queue[q_tail], (uint16_t)strlen(queue[q_tail]));
}

/**
 * Called from HAL_UART_TxCpltCallback when a DMA transmit completes.
 * Advances the queue and starts the next pending message.
 */
void uart_log_tx_complete(void)
{
    q_tail = (uint8_t)((q_tail + 1u) % LOG_QUEUE_SIZE);
    tx_busy = false;
    uart_log_tick();
}
