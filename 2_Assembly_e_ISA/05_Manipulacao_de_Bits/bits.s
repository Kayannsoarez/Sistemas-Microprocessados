/**
  * @file   bits.s
  * @brief  Manipulação de bits em assembly do Cortex-M0
  */

  .syntax unified
  .cpu cortex-m0
  .thumb

  .equ LAST_BIT, 31             /* posição do último bit de uma palavra */

  .text

/**
  * @brief  Liga um bit da variável apontada por p.
  * @param  r0: endereço p da variável de 32 bits
  * @param  r1: posição do bit, de 0 a 31
  * @retval Nenhum
  */
  .global SetBit
  .type SetBit, %function
SetBit:
  movs r2, #1
  lsls r2, r2, r1               /* máscara com 1 só na posição do bit */
  ldr  r3, [r0]
  orrs r3, r3, r2
  str  r3, [r0]
  bx   lr

  .size SetBit, .-SetBit

/**
  * @brief  Desliga um bit da variável apontada por p.
  * @param  r0: endereço p da variável de 32 bits
  * @param  r1: posição do bit, de 0 a 31
  * @retval Nenhum
  */
  .global ResetBit
  .type ResetBit, %function
ResetBit:
  movs r2, #1
  lsls r2, r2, r1
  ldr  r3, [r0]
  bics r3, r3, r2               /* zera em r3 os bits que valem 1 na máscara */
  str  r3, [r0]
  bx   lr

  .size ResetBit, .-ResetBit

/**
  * @brief  Inverte um bit da variável apontada por p.
  * @param  r0: endereço p da variável de 32 bits
  * @param  r1: posição do bit, de 0 a 31
  * @retval Nenhum
  */
  .global ToggleBit
  .type ToggleBit, %function
ToggleBit:
  movs r2, #1
  lsls r2, r2, r1
  ldr  r3, [r0]
  eors r3, r3, r2
  str  r3, [r0]
  bx   lr

  .size ToggleBit, .-ToggleBit

/**
  * @brief  Lê um bit da variável apontada por p.
  * @param  r0: endereço p da variável de 32 bits
  * @param  r1: posição do bit, de 0 a 31
  * @retval r0: estado do bit, 0 ou 1
  */
  .global ReadBit
  .type ReadBit, %function
ReadBit:
  ldr  r0, [r0]
  lsrs r0, r0, r1               /* leva o bit para a posição 0 */
  movs r2, #1
  ands r0, r0, r2               /* descarta os outros bits */
  bx   lr

  .size ReadBit, .-ReadBit

/**
  * @brief  Lê uma fatia de bits da variável apontada por p.
  * @param  r0: endereço p da variável de 32 bits
  * @param  r1: posição do primeiro bit da fatia, de 0 a 31
  * @param  r2: posição do último bit da fatia, de r1 a 31
  * @retval r0: bits da fatia, alinhados à direita
  */
  .global ReadBitSlice
  .type ReadBitSlice, %function
ReadBitSlice:
  ldr  r0, [r0]
  movs r3, #LAST_BIT
  subs r3, r3, r2               /* quantos bits sobram acima da fatia */
  lsls r0, r0, r3               /* descarta os bits acima */
  adds r3, r3, r1
  lsrs r0, r0, r3               /* descarta os bits abaixo e alinha */
  bx   lr

  .size ReadBitSlice, .-ReadBitSlice

/**
  * @brief  Descobre a ordem dos bytes na memória.
  * @retval r0: 1 para little endian, 0 para big endian
  */
  .global IsLittleEndian
  .type IsLittleEndian, %function
IsLittleEndian:
  push {r3, lr}                 /* r3 só reserva 4 bytes na pilha */
  movs r0, #1
  str  r0, [sp]                 /* guarda o número 1 em 4 bytes */
  mov  r1, sp
  ldrb r0, [r1]                 /* o 1º byte só vale 1 em little endian */
  pop  {r3, pc}

  .size IsLittleEndian, .-IsLittleEndian
