/**
  * @file   fatorial.s
  * @brief  Fatorial em assembly do Cortex-M0
  */

  .syntax unified
  .cpu cortex-m0
  .thumb

  .text

/**
  * @brief  Calcula o fatorial de n.
  * @note   Cabe em 32 bits até n = 12.
  * @param  r0: número n
  * @retval r0: n!, com 0! = 1
  */
  .global fatorial
  .type fatorial, %function
fatorial:
  movs r1, #1                   /* r1 = produto */
fatorial_loop:
  cmp  r0, #1
  bls  fatorial_end             /* termina quando n <= 1 */
  muls r1, r0, r1               /* produto = produto * n */
  subs r0, r0, #1
  b    fatorial_loop
fatorial_end:
  movs r0, r1
  bx   lr

  .size fatorial, .-fatorial
