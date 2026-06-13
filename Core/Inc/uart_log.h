#ifndef UART_LOG_H
#define UART_LOG_H

#include "stm32f4xx_hal.h"
#include <stdbool.h>

#define LOG_QUEUE_SIZE   8u
#define LOG_BUF_LEN      64u

void uart_log_init(UART_HandleTypeDef *huart);
void uart_log_print(const char *str);
void uart_log_tick(void);
void uart_log_tx_complete(void);

#endif /* UART_LOG_H */
