/**
  * @file   terminal.h
  * @brief  Terminal de comandos pela UART
  */

#ifndef TERMINAL_H
#define TERMINAL_H

#include "main.h"

HAL_StatusTypeDef Terminal_Start(UART_HandleTypeDef *huart);
void Terminal_Update(void);

#endif /* TERMINAL_H */
