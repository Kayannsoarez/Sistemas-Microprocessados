/**
  * @file   main.c
  * @brief  Compara a mesma função em C e em assembly, medindo os ciclos com o SysTick
  */

#include "stm32f0xx.h"

#define VECTOR_SIZE 64U

typedef int32_t (*SumFunction)(const int32_t *data, uint32_t size);

/* Funções escritas em sum_c.c e sum_asm.s */
int32_t sum_c(const int32_t *data, uint32_t size);
int32_t sum_asm(const int32_t *data, uint32_t size);

/* Globais e volatile para o depurador sempre encontrar os valores na memória */
volatile int32_t result_c;
volatile int32_t result_asm;
volatile uint32_t cycles_c;
volatile uint32_t cycles_asm;

static int32_t data[VECTOR_SIZE];

/**
  * @brief  Mede quantos ciclos uma função gasta, incluindo a chamada.
  * @param  function: função a medir
  * @param  result: recebe a soma calculada
  * @retval Número de ciclos
  */
static uint32_t Measure(SumFunction function, volatile int32_t *result)
{
  uint32_t start = SysTick->VAL;
  int32_t sum = function(data, VECTOR_SIZE);
  uint32_t end = SysTick->VAL;

  *result = sum;

  /* O SysTick conta para baixo e tem 24 bits */
  return (start - end) & SysTick_VAL_CURRENT_Msk;
}

/**
  * @brief  Preenche o vetor com 1 a 64 e mede as duas versões.
  * @retval Não retorna
  */
int main(void)
{
  for (uint32_t i = 0; i < VECTOR_SIZE; i++)
  {
    data[i] = (int32_t)i + 1;
  }

  /* SysTick livre, contando cada ciclo do processador */
  SysTick->LOAD = SysTick_LOAD_RELOAD_Msk;
  SysTick->VAL = 0;
  SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

  /* O contador só recarrega no ciclo seguinte ao início */
  while (SysTick->VAL == 0)
  {
  }

  cycles_c = Measure(sum_c, &result_c);
  cycles_asm = Measure(sum_asm, &result_asm);

  while (1)
  {
  }
}
