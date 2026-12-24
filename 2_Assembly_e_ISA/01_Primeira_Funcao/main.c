/**
  * @file   main.c
  * @brief  Chama, a partir do C, uma função escrita em assembly
  */

/* Função escrita em add.s */
int add(int a, int b);

/* Global e volatile para o depurador sempre encontrar o valor na memória */
volatile int result;

/**
  * @brief  Soma 2 + 3 e guarda o resultado em result.
  * @retval Não retorna
  */
int main(void)
{
  result = add(2, 3);

  while (1)
  {
  }
}
