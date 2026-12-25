/**
  * @file   w25q32.h
  * @brief  Memória flash W25Q32 (4 MB), por SPI
  */

#ifndef W25Q32_H
#define W25Q32_H

#include "main.h"

#define W25Q32_ID        0xEF4016U   /* fabricante Winbond, 32 Mbit */
#define W25Q32_PAGE_SIZE 256U

HAL_StatusTypeDef W25q32_Init(SPI_HandleTypeDef *hspi);
HAL_StatusTypeDef W25q32_ReadId(uint32_t *id);
HAL_StatusTypeDef W25q32_Read(uint32_t address, uint8_t *data, uint16_t size);
HAL_StatusTypeDef W25q32_EraseSector(uint32_t address);
HAL_StatusTypeDef W25q32_WritePage(uint32_t address, const uint8_t *data, uint16_t size);

#endif /* W25Q32_H */
