/**
  * @file   fibonacci.s
  * @brief  Calcula o 10º número de Fibonacci usando o CMP adicionado ao mini processador
  */

  .syntax unified
  .cpu cortex-m0
  .thumb

  .equ N, 10                    /* posição na sequência */

  .text

  subs r0, r0, r0               /* não há movs: subtrair de si mesmo dá zero */
  subs r1, r1, r1               /* r1 = número atual */
  adds r2, r0, #1               /* r2 = próximo número */
  subs r3, r3, r3               /* r3 = posição atual */
loop:
  adds r4, r1, r2               /* r4 = soma dos dois últimos */
  adds r1, r2, #0
  adds r2, r4, #0
  adds r3, #1
  cmp  r3, #N                   /* compara sem alterar o r3 */
  bne  loop
  str  r1, [r0]                 /* guarda o resultado no endereço 0 da memória */
end:
  b    end
