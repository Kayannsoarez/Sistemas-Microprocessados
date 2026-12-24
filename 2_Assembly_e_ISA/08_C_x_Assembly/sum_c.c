/**
  * @file   sum_c.c
  * @brief  Soma dos elementos de um vetor, versão em C
  */

#include <stdint.h>

/**
  * @brief  Soma os elementos de um vetor.
  * @param  data: vetor
  * @param  size: número de elementos
  * @retval Soma dos elementos
  */
int32_t sum_c(const int32_t *data, uint32_t size)
{
  int32_t sum = 0;

  for (uint32_t i = 0; i < size; i++)
  {
    sum += data[i];
  }
  return sum;
}
