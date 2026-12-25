/**
  * @file   terminal.c
  * @brief  Terminal de comandos pela UART
  */

#include "terminal.h"

#include <stdbool.h>
#include <string.h>

#include "uart_rx.h"

#define LINE_SIZE 32U
#define BACKSPACE '\b'
#define DELETE    '\x7F'                /* alguns terminais enviam este no lugar do backspace */

#define LED_ON  GPIO_PIN_RESET          /* o LED da placa acende em nível baixo */
#define LED_OFF GPIO_PIN_SET

typedef struct
{
  const char *name;
  void (*execute)(void);
} Command;

static UART_HandleTypeDef *terminal_uart;
static char line[LINE_SIZE];
static uint32_t length;

/**
  * @brief  Envia um texto.
  * @param  text: texto terminado em zero
  * @retval Nenhum
  */
static void Print(const char *text)
{
  HAL_UART_Transmit(terminal_uart, (const uint8_t *)text, (uint16_t)strlen(text), HAL_MAX_DELAY);
}

/**
  * @brief  Mostra se o LED está aceso.
  * @retval Nenhum
  */
static void ShowStatus(void)
{
  bool on = HAL_GPIO_ReadPin(LED_GPIO_Port, LED_Pin) == LED_ON;

  Print(on ? "LED ligado\r\n" : "LED desligado\r\n");
}

/**
  * @brief  Acende o LED.
  * @retval Nenhum
  */
static void TurnLedOn(void)
{
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, LED_ON);
  ShowStatus();
}

/**
  * @brief  Apaga o LED.
  * @retval Nenhum
  */
static void TurnLedOff(void)
{
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, LED_OFF);
  ShowStatus();
}

static const Command COMMANDS[] =
{
  {"led on", TurnLedOn},
  {"led off", TurnLedOff},
  {"status", ShowStatus},
};

#define COMMAND_COUNT (sizeof(COMMANDS) / sizeof(COMMANDS[0]))

/**
  * @brief  Executa a linha digitada.
  * @retval Nenhum
  */
static void ExecuteLine(void)
{
  for (uint32_t i = 0; i < COMMAND_COUNT; i++)
  {
    if (strcmp(line, COMMANDS[i].name) == 0)
    {
      COMMANDS[i].execute();
      return;
    }
  }
  Print("Comando desconhecido. Use: led on, led off ou status\r\n");
}

/**
  * @brief  Trata um caractere digitado e o mostra de volta.
  * @param  character: caractere recebido
  * @retval Nenhum
  */
static void HandleCharacter(char character)
{
  if (character == '\r' || character == '\n')
  {
    /* Uma linha vazia também cobre o par \r\n que alguns terminais enviam */
    if (length > 0U)
    {
      line[length] = '\0';
      length = 0;
      Print("\r\n");
      ExecuteLine();
      Print("> ");
    }
  }
  else if (character == BACKSPACE || character == DELETE)
  {
    if (length > 0U)
    {
      length--;
      Print("\b \b");
    }
  }
  else if (character >= ' ' && length < LINE_SIZE - 1U)
  {
    char echo[] = {character, '\0'};

    line[length] = character;
    length++;
    Print(echo);
  }
}

/**
  * @brief  Mostra a apresentação e começa a receber.
  * @param  huart: UART ligada ao computador
  * @retval HAL_OK se a recepção começou
  */
HAL_StatusTypeDef Terminal_Start(UART_HandleTypeDef *huart)
{
  terminal_uart = huart;
  Print("\r\nTerminal do STM32F030F4P6\r\nComandos: led on, led off, status\r\n> ");
  return UartRx_Start(huart);
}

/**
  * @brief  Trata os caracteres que chegaram. Deve ser chamada sem parar.
  * @retval Nenhum
  */
void Terminal_Update(void)
{
  char character;

  while (UartRx_Read(&character))
  {
    HandleCharacter(character);
  }
}
