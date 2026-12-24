/**
  * @file   main.c
  * @brief  Testa as funções de manipulação de bits escritas em assembly
  */

#define INITIAL_VALUE 0x000000F0UL

/* Funções escritas em bits.s */
void SetBit(unsigned long *p, unsigned char bitn);
void ResetBit(unsigned long *p, unsigned char bitn);
void ToggleBit(unsigned long *p, unsigned char bitn);
unsigned char ReadBit(unsigned long *p, unsigned char bitn);
unsigned long ReadBitSlice(unsigned long *p, unsigned char bitstart, unsigned char bitend);
unsigned char IsLittleEndian(void);

/* Globais para o depurador sempre encontrar os valores na memória */
unsigned long set_value = INITIAL_VALUE;
unsigned long reset_value = INITIAL_VALUE;
unsigned long toggle_value = INITIAL_VALUE;
unsigned long read_value = INITIAL_VALUE;
volatile unsigned char bit_result;
volatile unsigned long slice_result;
volatile unsigned char little_endian;

/**
  * @brief  Chama as funções e guarda os resultados.
  * @retval Não retorna
  */
int main(void)
{
  SetBit(&set_value, 0);
  ResetBit(&reset_value, 4);
  ToggleBit(&toggle_value, 31);
  bit_result = ReadBit(&read_value, 7);
  slice_result = ReadBitSlice(&read_value, 2, 5);
  little_endian = IsLittleEndian();

  while (1)
  {
  }
}
