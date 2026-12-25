/**
  * @file   w25q32.c
  * @brief  Memória flash W25Q32 (4 MB), por SPI
  */

#include "w25q32.h"

#include <stdbool.h>

#define COMMAND_WRITE_PAGE   0x02U
#define COMMAND_READ         0x03U
#define COMMAND_READ_STATUS  0x05U
#define COMMAND_WRITE_ENABLE 0x06U
#define COMMAND_ERASE_SECTOR 0x20U   /* 4 KB */
#define COMMAND_READ_ID      0x9FU
#define COMMAND_WAKE_UP      0xABU

#define STATUS_BUSY      0x01U
#define TIMEOUT_MS       100U
#define BUSY_TIMEOUT_MS  500U        /* apagar um setor leva até 400 ms */
#define WAKE_UP_MS       2U

static SPI_HandleTypeDef *flash_spi;

/**
  * @brief  Ativa ou libera a memória no barramento.
  * @param  selected: true para ativar
  * @retval Nenhum
  */
static void Select(bool selected)
{
  HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, selected ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

/**
  * @brief  Envia só um comando, sem dados.
  * @param  command: código do comando
  * @retval HAL_OK se foi enviado
  */
static HAL_StatusTypeDef SendCommand(uint8_t command)
{
  Select(true);
  HAL_StatusTypeDef status = HAL_SPI_Transmit(flash_spi, &command, 1, TIMEOUT_MS);
  Select(false);
  return status;
}

/**
  * @brief  Envia um comando e o endereço, e deixa a memória ativa.
  * @param  command: código do comando
  * @param  address: endereço de 24 bits
  * @retval HAL_OK se foi enviado
  */
static HAL_StatusTypeDef BeginAddress(uint8_t command, uint32_t address)
{
  uint8_t header[] = {command, (uint8_t)(address >> 16), (uint8_t)(address >> 8), (uint8_t)address};

  Select(true);
  return HAL_SPI_Transmit(flash_spi, header, sizeof(header), TIMEOUT_MS);
}

/**
  * @brief  Espera a memória terminar de gravar ou apagar.
  * @retval HAL_OK se terminou, HAL_TIMEOUT se demorou demais
  */
static HAL_StatusTypeDef WaitReady(void)
{
  uint8_t command = COMMAND_READ_STATUS;
  uint8_t flash_status = STATUS_BUSY;
  uint32_t start = HAL_GetTick();

  while (flash_status & STATUS_BUSY)
  {
    if (HAL_GetTick() - start > BUSY_TIMEOUT_MS)
    {
      return HAL_TIMEOUT;
    }

    Select(true);
    HAL_StatusTypeDef status = HAL_SPI_Transmit(flash_spi, &command, 1, TIMEOUT_MS);
    if (status == HAL_OK)
    {
      status = HAL_SPI_Receive(flash_spi, &flash_status, 1, TIMEOUT_MS);
    }
    Select(false);
    if (status != HAL_OK)
    {
      return status;
    }
  }
  return HAL_OK;
}

/**
  * @brief  Guarda o SPI usado e acorda a memória, caso esteja em baixo consumo.
  * @param  hspi: SPI ligado à memória
  * @retval HAL_OK se o comando foi enviado
  */
HAL_StatusTypeDef W25q32_Init(SPI_HandleTypeDef *hspi)
{
  flash_spi = hspi;

  HAL_StatusTypeDef status = SendCommand(COMMAND_WAKE_UP);

  HAL_Delay(WAKE_UP_MS);
  return status;
}

/**
  * @brief  Lê a identificação da memória.
  * @param  id: recebe fabricante, tipo e capacidade, um byte cada
  * @retval HAL_OK se a leitura terminou
  */
HAL_StatusTypeDef W25q32_ReadId(uint32_t *id)
{
  uint8_t command = COMMAND_READ_ID;
  uint8_t data[3] = {0};

  Select(true);
  HAL_StatusTypeDef status = HAL_SPI_Transmit(flash_spi, &command, 1, TIMEOUT_MS);
  if (status == HAL_OK)
  {
    status = HAL_SPI_Receive(flash_spi, data, sizeof(data), TIMEOUT_MS);
  }
  Select(false);

  *id = (uint32_t)data[0] << 16 | (uint32_t)data[1] << 8 | data[2];
  return status;
}

/**
  * @brief  Lê dados da memória.
  * @param  address: primeiro endereço
  * @param  data: recebe os dados
  * @param  size: número de bytes
  * @retval HAL_OK se a leitura terminou
  */
HAL_StatusTypeDef W25q32_Read(uint32_t address, uint8_t *data, uint16_t size)
{
  HAL_StatusTypeDef status = BeginAddress(COMMAND_READ, address);

  if (status == HAL_OK)
  {
    status = HAL_SPI_Receive(flash_spi, data, size, TIMEOUT_MS);
  }
  Select(false);
  return status;
}

/**
  * @brief  Apaga um setor de 4 KB. Todos os bytes passam a valer 0xFF.
  * @param  address: qualquer endereço dentro do setor
  * @retval HAL_OK se o setor foi apagado
  */
HAL_StatusTypeDef W25q32_EraseSector(uint32_t address)
{
  HAL_StatusTypeDef status = SendCommand(COMMAND_WRITE_ENABLE);

  if (status == HAL_OK)
  {
    status = BeginAddress(COMMAND_ERASE_SECTOR, address);
    Select(false);
  }
  return status == HAL_OK ? WaitReady() : status;
}

/**
  * @brief  Grava dados em uma página já apagada.
  * @param  address: primeiro endereço
  * @param  data: dados
  * @param  size: número de bytes, sem passar do fim da página de 256 bytes
  * @retval HAL_OK se os dados foram gravados
  */
HAL_StatusTypeDef W25q32_WritePage(uint32_t address, const uint8_t *data, uint16_t size)
{
  if (address % W25Q32_PAGE_SIZE + size > W25Q32_PAGE_SIZE)
  {
    return HAL_ERROR;
  }

  HAL_StatusTypeDef status = SendCommand(COMMAND_WRITE_ENABLE);

  if (status == HAL_OK)
  {
    status = BeginAddress(COMMAND_WRITE_PAGE, address);
    if (status == HAL_OK)
    {
      status = HAL_SPI_Transmit(flash_spi, (uint8_t *)data, size, TIMEOUT_MS);
    }
    Select(false);
  }
  return status == HAL_OK ? WaitReady() : status;
}
