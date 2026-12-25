/**
  * @file   morse.c
  * @brief  Transmissão de textos em código Morse pelo LED
  */

#include "morse.h"

#include <ctype.h>
#include <stddef.h>

#include "main.h"

/* Tempos do Morse internacional, todos múltiplos do ponto */
#define DOT_MS         200U
#define DASH_MS        (3U * DOT_MS)
#define SYMBOL_GAP_MS  DOT_MS          /* entre os sinais de uma letra */
#define LETTER_GAP_MS  (3U * DOT_MS)
#define WORD_GAP_MS    (7U * DOT_MS)

#define LED_ON  GPIO_PIN_RESET         /* o LED da placa acende em nível baixo */
#define LED_OFF GPIO_PIN_SET

static const char *const LETTERS[] =
{
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",      /* A a I */
  ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",    /* J a R */
  "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."            /* S a Z */
};

static const char *const DIGITS[] =
{
  "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."
};

/**
  * @brief  Procura o código Morse de um caractere.
  * @param  character: letra sem acento ou número
  * @retval Pontos e traços, ou NULL se o caractere não tem código
  */
static const char *GetCode(char character)
{
  int upper = toupper((unsigned char)character);

  if (upper >= 'A' && upper <= 'Z')
  {
    return LETTERS[upper - 'A'];
  }
  if (upper >= '0' && upper <= '9')
  {
    return DIGITS[upper - '0'];
  }
  return NULL;
}

/**
  * @brief  Pisca os pontos e traços de um caractere.
  * @param  code: pontos e traços
  * @retval Nenhum
  */
static void SendCode(const char *code)
{
  for (; *code != '\0'; code++)
  {
    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, LED_ON);
    HAL_Delay(*code == '.' ? DOT_MS : DASH_MS);
    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, LED_OFF);
    HAL_Delay(SYMBOL_GAP_MS);
  }
}

/**
  * @brief  Transmite um texto e espera o intervalo de fim de palavra.
  * @param  text: letras sem acento, números e espaços. O resto é ignorado
  * @retval Nenhum
  */
void Morse_Send(const char *text)
{
  for (; *text != '\0'; text++)
  {
    const char *code = GetCode(*text);

    if (code != NULL)
    {
      SendCode(code);
      HAL_Delay(LETTER_GAP_MS - SYMBOL_GAP_MS);
    }
    else if (*text == ' ')
    {
      HAL_Delay(WORD_GAP_MS - LETTER_GAP_MS);
    }
  }
  HAL_Delay(WORD_GAP_MS - LETTER_GAP_MS);
}
