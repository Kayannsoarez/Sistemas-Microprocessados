/**
  * @file   matriz.s
  * @brief  Preenchimento de matriz em assembly do Cortex-M0
  */

  .syntax unified
  .cpu cortex-m0
  .thumb

  .equ SAVED_BYTES, 20          /* 5 registradores salvos na entrada, 4 bytes cada */

  .text

/**
  * @brief  Preenche uma matriz: p[i][j] = a * i + b * j.
  * @param  r0: número de linhas
  * @param  r1: número de colunas
  * @param  r2: a, quanto o valor cresce a cada linha
  * @param  r3: b, quanto o valor cresce a cada coluna
  * @param  pilha: endereço p da matriz (5º parâmetro)
  * @retval Nenhum
  */
  .global matriz
  .type matriz, %function
matriz:
  push {r4-r7, lr}
  ldr  r4, [sp, #SAVED_BYTES]   /* r4 = p, logo acima do que foi salvo */
  movs r5, #0                   /* r5 = valor do início da linha */
matriz_line:
  cmp  r0, #0
  ble  matriz_end
  movs r6, r5                   /* r6 = valor do elemento */
  movs r7, r1                   /* r7 = colunas que faltam */
matriz_column:
  cmp  r7, #0
  ble  matriz_next_line
  stmia r4!, {r6}               /* grava o valor e avança para o próximo elemento */
  adds r6, r6, r3
  subs r7, r7, #1
  b    matriz_column
matriz_next_line:
  adds r5, r5, r2
  subs r0, r0, #1
  b    matriz_line
matriz_end:
  pop  {r4-r7, pc}

  .size matriz, .-matriz
