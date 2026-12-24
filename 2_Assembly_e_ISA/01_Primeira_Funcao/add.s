/**
  * @file   add.s
  * @brief  Soma em assembly do Cortex-M0
  */

  .syntax unified
  .cpu cortex-m0
  .thumb

  .text

/**
  * @brief  Soma dois números inteiros.
  * @param  r0: primeiro número
  * @param  r1: segundo número
  * @retval r0: resultado da soma
  */
  .global add
  .type add, %function
add:
  adds r0, r0, r1       /* r0 = r0 + r1 */
  bx   lr               /* volta para quem chamou */

  .size add, .-add
