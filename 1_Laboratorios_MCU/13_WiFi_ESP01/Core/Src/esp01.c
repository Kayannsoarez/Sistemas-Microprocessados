/**
  * @file   esp01.c
  * @brief  Procura redes Wi-Fi com o módulo ESP-01, por comandos AT
  */

#include "esp01.h"

#include <stdlib.h>
#include <string.h>

#include "uart_rx.h"

#define LINE_SIZE          96U
#define BOOT_MS            1000U     /* tempo para o módulo ligar */
#define COMMAND_TIMEOUT_MS 1000U
#define SCAN_TIMEOUT_MS    10000U
#define ATTEMPTS           3U

#define NETWORK_PREFIX "+CWLAP:("

typedef void (*LineHandler)(const char *line);

static UART_HandleTypeDef *esp_uart;

/* Lista que está sendo preenchida pela busca */
static WifiNetwork *scan_networks;
static uint32_t scan_max;
static uint32_t scan_count;

/**
  * @brief  Recebe uma linha do módulo. O que não couber é cortado.
  * @param  line: recebe a linha, sem o fim de linha
  * @param  start: instante em que o comando foi enviado
  * @param  timeout: tempo máximo desde o envio, em milissegundos
  * @retval true se a linha chegou a tempo
  */
static bool ReadLine(char line[LINE_SIZE], uint32_t start, uint32_t timeout)
{
  uint32_t length = 0;
  char character;

  while (HAL_GetTick() - start < timeout)
  {
    if (!UartRx_Read(&character) || character == '\r')
    {
      continue;
    }
    if (character == '\n')
    {
      line[length] = '\0';
      return true;
    }
    if (length < LINE_SIZE - 1U)
    {
      line[length] = character;
      length++;
    }
  }
  return false;
}

/**
  * @brief  Envia um comando AT e espera o OK.
  * @param  command: comando terminado em \r\n
  * @param  timeout: tempo máximo da resposta, em milissegundos
  * @param  handler: chamada a cada linha da resposta, ou NULL
  * @retval true se o módulo respondeu OK
  */
static bool SendCommand(const char *command, uint32_t timeout, LineHandler handler)
{
  char line[LINE_SIZE];
  uint32_t start = HAL_GetTick();

  if (HAL_UART_Transmit(esp_uart, (const uint8_t *)command, (uint16_t)strlen(command), timeout) != HAL_OK)
  {
    return false;
  }

  while (ReadLine(line, start, timeout))
  {
    if (strcmp(line, "OK") == 0)
    {
      return true;
    }
    if (strcmp(line, "ERROR") == 0 || strcmp(line, "FAIL") == 0)
    {
      return false;
    }
    if (handler != NULL)
    {
      handler(line);
    }
  }
  return false;
}

/**
  * @brief  Guarda a rede descrita em uma linha +CWLAP:(3,"nome",-60,...).
  * @param  line: linha da resposta
  * @retval Nenhum
  */
static void HandleNetwork(const char *line)
{
  const size_t prefix_length = strlen(NETWORK_PREFIX);

  if (scan_count >= scan_max || strncmp(line, NETWORK_PREFIX, prefix_length) != 0)
  {
    return;
  }

  const char *text = strchr(line + prefix_length, '"');
  WifiNetwork *network = &scan_networks[scan_count];
  uint32_t length = 0;

  if (text == NULL)
  {
    return;
  }

  for (text++; *text != '"' && *text != '\0'; text++)
  {
    /* O módulo põe uma barra invertida antes dos caracteres especiais do nome */
    if (*text == '\\' && text[1] != '\0')
    {
      text++;
    }
    if (length < ESP01_NAME_SIZE - 1U)
    {
      network->name[length] = *text;
      length++;
    }
  }
  network->name[length] = '\0';

  /* Depois do nome vem ",-60". Redes ocultas têm o nome vazio e ficam de fora */
  if (strncmp(text, "\",", 2) == 0 && length > 0U)
  {
    network->signal = strtol(text + 2, NULL, 10);
    scan_count++;
  }
}

/**
  * @brief  Espera o módulo ligar e o coloca no modo estação.
  * @param  huart: UART ligada ao módulo, em 115200 bps
  * @retval true se o módulo respondeu
  */
bool Esp01_Init(UART_HandleTypeDef *huart)
{
  esp_uart = huart;
  HAL_Delay(BOOT_MS);
  if (UartRx_Start(huart) != HAL_OK)
  {
    return false;
  }

  for (uint32_t i = 0; i < ATTEMPTS; i++)
  {
    if (SendCommand("AT\r\n", COMMAND_TIMEOUT_MS, NULL))
    {
      return SendCommand("AT+CWMODE=1\r\n", COMMAND_TIMEOUT_MS, NULL);
    }
  }
  return false;
}

/**
  * @brief  Procura as redes próximas.
  * @param  networks: recebe as redes encontradas
  * @param  max_networks: número máximo de redes
  * @param  count: recebe o número de redes encontradas
  * @retval true se a busca terminou
  */
bool Esp01_Scan(WifiNetwork *networks, uint32_t max_networks, uint32_t *count)
{
  scan_networks = networks;
  scan_max = max_networks;
  scan_count = 0;

  bool success = SendCommand("AT+CWLAP\r\n", SCAN_TIMEOUT_MS, HandleNetwork);

  *count = scan_count;
  return success;
}
