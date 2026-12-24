/**
  * @file   decisions.s
  * @brief  Decisões, laços e flags em assembly do Cortex-M0
  */

  .syntax unified
  .cpu cortex-m0
  .thumb

  .equ FLAGS_SHIFT, 28          /* N, Z, C e V ficam nos bits 31 a 28 do APSR */

  .text

/**
  * @brief  Devolve o maior de dois números (if).
  * @param  r0: primeiro número, com sinal
  * @param  r1: segundo número, com sinal
  * @retval r0: maior dos dois
  */
  .global max
  .type max, %function
max:
  cmp  r0, r1                   /* calcula r0 - r1 só para atualizar as flags */
  bge  max_end                  /* se r0 >= r1, o maior já está em r0 */
  movs r0, r1
max_end:
  bx   lr

  .size max, .-max

/**
  * @brief  Soma os números de 1 até n (while).
  * @param  r0: último número da soma
  * @retval r0: 1 + 2 + ... + n, ou 0 se n for 0
  */
  .global sum_to
  .type sum_to, %function
sum_to:
  movs r1, #0                   /* r1 = soma */
sum_to_loop:
  cmp  r0, #0
  beq  sum_to_end               /* sai do laço quando n chega a 0 */
  adds r1, r1, r0
  subs r0, r0, #1
  b    sum_to_loop
sum_to_end:
  movs r0, r1
  bx   lr

  .size sum_to, .-sum_to

/**
  * @brief  Compara dois números e devolve as flags geradas.
  * @param  r0: primeiro número
  * @param  r1: segundo número
  * @retval r0: flags nos bits 3 a 0, na ordem N, Z, C e V
  */
  .global compare_flags
  .type compare_flags, %function
compare_flags:
  cmp  r0, r1
  mrs  r0, apsr                 /* lê o registrador que guarda as flags */
  lsrs r0, r0, #FLAGS_SHIFT
  bx   lr

  .size compare_flags, .-compare_flags
