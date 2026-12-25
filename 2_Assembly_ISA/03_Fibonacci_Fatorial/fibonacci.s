/**
  * @file   fibonacci.s
  * @brief  Sequência de Fibonacci em assembly do Cortex-M0
  */

  .syntax unified
  .cpu cortex-m0
  .thumb

  .text

/**
  * @brief  Calcula o n-ésimo número de Fibonacci.
  * @note   Cabe em 32 bits até n = 47.
  * @param  r0: posição n, com fibonacci(0) = 0 e fibonacci(1) = 1
  * @retval r0: n-ésimo número da sequência
  */
  .global fibonacci
  .type fibonacci, %function
fibonacci:
  movs r1, #0                   /* r1 = número atual */
  movs r2, #1                   /* r2 = próximo número */
fibonacci_loop:
  cmp  r0, #0
  beq  fibonacci_end
  adds r3, r1, r2               /* r3 = soma dos dois últimos */
  movs r1, r2
  movs r2, r3
  subs r0, r0, #1
  b    fibonacci_loop
fibonacci_end:
  movs r0, r1
  bx   lr

  .size fibonacci, .-fibonacci
