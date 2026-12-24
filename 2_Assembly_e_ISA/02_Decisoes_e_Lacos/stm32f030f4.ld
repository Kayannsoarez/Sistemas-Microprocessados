/* Mapa de memória do STM32F030F4P6: 16 KB de flash e 4 KB de RAM */

ENTRY(Reset_Handler)

/* Início e fim da função _init, que a biblioteca C chama antes da main */
INPUT(crti.o crtn.o)

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 16K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 4K
}

/* A pilha começa no fim da RAM e cresce para baixo */
_estack = ORIGIN(RAM) + LENGTH(RAM);
_min_stack_size = 1K;

SECTIONS
{
  /* A tabela de vetores precisa ser a primeira coisa da flash */
  .isr_vector :
  {
    KEEP(*(.isr_vector))
  } > FLASH

  /* Código e constantes */
  .text :
  {
    *(.text*)
    KEEP(*(.init))
    KEEP(*(.fini))
    *(.rodata*)
    . = ALIGN(4);
  } > FLASH

  /* Funções que rodam antes da main, usadas pela biblioteca C */
  .init_array (READONLY) :
  {
    PROVIDE_HIDDEN(__preinit_array_start = .);
    KEEP(*(.preinit_array*))
    PROVIDE_HIDDEN(__preinit_array_end = .);
    PROVIDE_HIDDEN(__init_array_start = .);
    KEEP(*(SORT(.init_array.*)))
    KEEP(*(.init_array*))
    PROVIDE_HIDDEN(__init_array_end = .);
  } > FLASH

  /* Variáveis com valor inicial: ficam na flash e o startup copia para a RAM */
  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data*)
    . = ALIGN(4);
    _edata = .;
  } > RAM AT > FLASH
  _sidata = LOADADDR(.data);

  /* Variáveis sem valor inicial: o startup preenche com zero */
  .bss (NOLOAD) :
  {
    . = ALIGN(4);
    _sbss = .;
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
  } > RAM

  /* Gera erro na compilação se não sobrar espaço para a pilha */
  .stack (NOLOAD) :
  {
    . = . + _min_stack_size;
  } > RAM
}
