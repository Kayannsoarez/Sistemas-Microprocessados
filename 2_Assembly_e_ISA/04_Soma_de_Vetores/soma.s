/**
  * @file   soma.s
  * @brief  Soma de vetores em assembly do Cortex-M0
  */

  .syntax unified
  .cpu cortex-m0
  .thumb

  .text

/**
  * @brief  Soma dois vetores, elemento por elemento: p1[i] = p1[i] + p2[i].
  * @param  r0: endereço do vetor p1, que também recebe o resultado
  * @param  r1: endereço do vetor p2
  * @param  r2: número de elementos n
  * @retval Nenhum
  */
  .global soma
  .type soma, %function
soma:
  push {r4, lr}                 /* r4 precisa ser devolvido como estava */
soma_loop:
  cmp  r2, #0
  ble  soma_end
  ldr  r3, [r0]                 /* r3 = p1[i] */
  ldr  r4, [r1]                 /* r4 = p2[i] */
  adds r3, r3, r4
  str  r3, [r0]                 /* p1[i] = soma */
  adds r0, r0, #4               /* cada int ocupa 4 bytes */
  adds r1, r1, #4
  subs r2, r2, #1
  b    soma_loop
soma_end:
  pop  {r4, pc}

  .size soma, .-soma
