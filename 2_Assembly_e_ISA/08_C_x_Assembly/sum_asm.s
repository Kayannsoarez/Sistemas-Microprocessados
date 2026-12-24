/**
  * @file   sum_asm.s
  * @brief  Soma dos elementos de um vetor, versão em assembly
  */

  .syntax unified
  .cpu cortex-m0
  .thumb

  .text

/**
  * @brief  Soma os elementos de um vetor.
  * @param  r0: endereço do vetor
  * @param  r1: número de elementos
  * @retval r0: soma dos elementos
  */
  .global sum_asm
  .type sum_asm, %function
sum_asm:
  movs r2, #0                   /* r2 = soma */
  cmp  r1, #0
  beq  sum_asm_end
sum_asm_loop:
  ldmia r0!, {r3}               /* lê o elemento e já avança o endereço */
  adds r2, r2, r3
  subs r1, r1, #1               /* conta para baixo: dispensa o cmp */
  bne  sum_asm_loop
sum_asm_end:
  movs r0, r2
  bx   lr

  .size sum_asm, .-sum_asm
