/**
  * @file   r2r.c
  * @brief  Conversor digital-analógico de 8 bits com a rede de resistores R2R
  */

#include "r2r.h"

#include "main.h"

#define R2R_PINS 0xFFU    /* PA0 (bit menos significativo) a PA7 */

/**
  * @brief  Coloca um valor nos 8 pinos ao mesmo tempo.
  * @param  value: 0 para 0 V, 255 para quase 3,3 V
  * @retval Nenhum
  */
void R2r_Write(uint8_t value)
{
  /* A metade alta do BSRR desliga pinos e a baixa liga. A baixa tem prioridade */
  GPIOA->BSRR = (R2R_PINS << 16) | value;
}
