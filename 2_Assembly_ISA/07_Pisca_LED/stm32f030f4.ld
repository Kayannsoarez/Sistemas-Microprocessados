/* Mapa de memória do STM32F030F4P6: 16 KB de flash e 4 KB de RAM */

ENTRY(Reset_Handler)

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 16K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 4K
}

/* A pilha começa no fim da RAM e cresce para baixo */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
  /* A tabela de vetores precisa ser a primeira coisa da flash */
  .isr_vector :
  {
    KEEP(*(.isr_vector))
  } > FLASH

  .text :
  {
    *(.text*)
  } > FLASH
}
