/**
  * @file   keypad.c
  * @brief  Leitura de um teclado matricial 4x4
  */

#include "keypad.h"

#include "main.h"

#define ROWS        4U
#define COLUMNS     4U
#define DEBOUNCE_MS 20U              /* tempo parado para aceitar a tecla */
#define SETTLE_LOOPS 50U             /* espera o nível da coluna estabilizar */

typedef struct
{
  GPIO_TypeDef *port;
  uint16_t pin;
} Pin;

static const Pin ROW_PINS[ROWS] =
{
  {ROW1_GPIO_Port, ROW1_Pin}, {ROW2_GPIO_Port, ROW2_Pin},
  {ROW3_GPIO_Port, ROW3_Pin}, {ROW4_GPIO_Port, ROW4_Pin}
};

static const Pin COLUMN_PINS[COLUMNS] =
{
  {COLUMN1_GPIO_Port, COLUMN1_Pin}, {COLUMN2_GPIO_Port, COLUMN2_Pin},
  {COLUMN3_GPIO_Port, COLUMN3_Pin}, {COLUMN4_GPIO_Port, COLUMN4_Pin}
};

static const char KEYS[ROWS][COLUMNS] =
{
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

/**
  * @brief  Varre o teclado: ativa uma linha por vez e lê as colunas.
  * @retval Primeira tecla encontrada, ou KEYPAD_NO_KEY
  */
static char Scan(void)
{
  char key = KEYPAD_NO_KEY;

  for (uint32_t row = 0; row < ROWS && key == KEYPAD_NO_KEY; row++)
  {
    HAL_GPIO_WritePin(ROW_PINS[row].port, ROW_PINS[row].pin, GPIO_PIN_RESET);
    for (volatile uint32_t i = 0; i < SETTLE_LOOPS; i++)
    {
    }

    for (uint32_t column = 0; column < COLUMNS; column++)
    {
      if (HAL_GPIO_ReadPin(COLUMN_PINS[column].port, COLUMN_PINS[column].pin) == GPIO_PIN_RESET)
      {
        key = KEYS[row][column];
        break;
      }
    }
    HAL_GPIO_WritePin(ROW_PINS[row].port, ROW_PINS[row].pin, GPIO_PIN_SET);
  }
  return key;
}

/**
  * @brief  Informa a tecla que acabou de ser apertada, ignorando o repique.
  * @note   Deve ser chamada sem parar no laço principal.
  * @retval Tecla, uma única vez a cada aperto, ou KEYPAD_NO_KEY
  */
char Keypad_GetKey(void)
{
  static char stable_key = KEYPAD_NO_KEY;
  static char last_key = KEYPAD_NO_KEY;
  static uint32_t last_change = 0;

  char key = Scan();
  uint32_t now = HAL_GetTick();

  if (key != last_key)
  {
    last_key = key;
    last_change = now;
  }

  if (key == stable_key || now - last_change < DEBOUNCE_MS)
  {
    return KEYPAD_NO_KEY;
  }

  stable_key = key;
  return stable_key;
}
