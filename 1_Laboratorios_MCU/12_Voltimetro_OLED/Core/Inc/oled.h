/**
  * @file   oled.h
  * @brief  Display OLED de 128x64 pontos com controlador SSD1306, por I2C
  */

#ifndef OLED_H
#define OLED_H

#include "main.h"

#define OLED_WIDTH       128U
#define OLED_LINES       8U     /* linhas de 8 pontos de altura */
#define OLED_CHAR_WIDTH  6U     /* 5 pontos da letra e 1 de espaço */
#define OLED_LINE_LENGTH (OLED_WIDTH / OLED_CHAR_WIDTH)

HAL_StatusTypeDef Oled_Init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef Oled_Clear(void);
HAL_StatusTypeDef Oled_WriteText(uint8_t line, uint8_t column, const char *text);
HAL_StatusTypeDef Oled_WriteBigText(uint8_t line, uint8_t column, const char *text);
HAL_StatusTypeDef Oled_DrawBar(uint8_t line, uint8_t width);

#endif /* OLED_H */
