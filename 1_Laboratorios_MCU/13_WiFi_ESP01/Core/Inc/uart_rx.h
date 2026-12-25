/**
  * @file   uart_rx.h
  * @brief  Recepção da UART por interrupção, com fila
  */

#ifndef UART_RX_H
#define UART_RX_H

#include <stdbool.h>

#include "main.h"

HAL_StatusTypeDef UartRx_Start(UART_HandleTypeDef *huart);
bool UartRx_Read(char *character);

#endif /* UART_RX_H */
