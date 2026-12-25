/**
  * @file   main.c
  * @brief  Testa as funções de decisão, laço e flags escritas em assembly
  */

#include <stdint.h>

/* Funções escritas em decisions.s */
int32_t max(int32_t a, int32_t b);
uint32_t sum_to(uint32_t n);
uint32_t compare_flags(int32_t a, int32_t b);

/* Globais e volatile para o depurador sempre encontrar os valores na memória */
volatile int32_t max_result;
volatile uint32_t sum_result;
volatile uint32_t flags_equal;
volatile uint32_t flags_less;
volatile uint32_t flags_overflow;

/**
  * @brief  Chama as funções e guarda os resultados.
  * @retval Não retorna
  */
int main(void)
{
  max_result = max(-7, 4);
  sum_result = sum_to(10);

  flags_equal = compare_flags(5, 5);
  flags_less = compare_flags(3, 5);
  flags_overflow = compare_flags(INT32_MIN, 1);

  while (1)
  {
  }
}
