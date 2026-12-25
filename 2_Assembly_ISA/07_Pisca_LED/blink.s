/**
  * @file   blink.s
  * @brief  Pisca o LED da placa (PB1), sem nenhuma linha de C
  */

  .syntax unified
  .cpu cortex-m0
  .thumb

/* Registradores usados */
  .equ RCC_AHBENR,   0x40021014 /* liga o clock das portas */
  .equ GPIOB,        0x48000400
  .equ GPIO_MODER,   0x00       /* modo de cada pino, 2 bits por pino */
  .equ GPIO_ODR,     0x14       /* nível de saída de cada pino */

  .equ GPIOB_CLOCK,  1 << 18    /* bit do GPIOB em RCC_AHBENR */
  .equ LED_PIN,      1
  .equ LED_MASK,     1 << LED_PIN
  .equ LED_MODE,     3 << (2 * LED_PIN)
  .equ LED_OUTPUT,   1 << (2 * LED_PIN)

/* O chip liga com clock de 8 MHz e cada volta da espera gasta 4 ciclos */
  .equ CLOCK_HZ,     8000000
  .equ LOOP_CYCLES,  4
  .equ HALF_SECOND,  CLOCK_HZ / LOOP_CYCLES / 2

/* Tabela de vetores: o processador lê a pilha e o Reset_Handler ao ligar */
  .section .isr_vector, "a", %progbits
  .word _estack
  .word Reset_Handler
  .word Fault_Handler           /* NMI */
  .word Fault_Handler           /* HardFault */

  .text

/**
  * @brief  Primeiro código que roda ao ligar: configura o pino e pisca o LED.
  * @retval Não retorna
  */
  .global Reset_Handler
  .type Reset_Handler, %function
Reset_Handler:
  ldr  r0, =RCC_AHBENR
  ldr  r1, [r0]
  ldr  r2, =GPIOB_CLOCK
  orrs r1, r1, r2
  str  r1, [r0]                 /* liga o clock do GPIOB */

  ldr  r4, =GPIOB
  ldr  r1, [r4, #GPIO_MODER]
  movs r2, #LED_MODE
  bics r1, r1, r2
  movs r2, #LED_OUTPUT
  orrs r1, r1, r2
  str  r1, [r4, #GPIO_MODER]    /* PB1 como saída */

blink_loop:
  ldr  r1, [r4, #GPIO_ODR]
  movs r2, #LED_MASK
  eors r1, r1, r2
  str  r1, [r4, #GPIO_ODR]      /* inverte o LED */
  ldr  r0, =HALF_SECOND
  bl   delay
  b    blink_loop

  .size Reset_Handler, .-Reset_Handler

/**
  * @brief  Espera parada, contando voltas.
  * @param  r0: número de voltas, maior que zero
  * @retval Nenhum
  */
  .type delay, %function
delay:
  subs r0, r0, #1               /* 1 ciclo */
  bne  delay                    /* 3 ciclos quando volta */
  bx   lr

  .size delay, .-delay

/**
  * @brief  Trava o programa se acontecer uma falha.
  * @retval Não retorna
  */
  .type Fault_Handler, %function
Fault_Handler:
  b    Fault_Handler

  .size Fault_Handler, .-Fault_Handler
