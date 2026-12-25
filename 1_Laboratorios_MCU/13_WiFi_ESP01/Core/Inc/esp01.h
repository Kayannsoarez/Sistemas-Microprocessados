/**
  * @file   esp01.h
  * @brief  Procura redes Wi-Fi com o módulo ESP-01, por comandos AT
  */

#ifndef ESP01_H
#define ESP01_H

#include <stdbool.h>

#include "main.h"

#define ESP01_NAME_SIZE 17U    /* 16 letras do nome da rede e o fim do texto */

typedef struct
{
  char name[ESP01_NAME_SIZE];
  int32_t signal;              /* em dBm: quanto mais perto de zero, mais forte */
} WifiNetwork;

bool Esp01_Init(UART_HandleTypeDef *huart);
bool Esp01_Scan(WifiNetwork *networks, uint32_t max_networks, uint32_t *count);

#endif /* ESP01_H */
