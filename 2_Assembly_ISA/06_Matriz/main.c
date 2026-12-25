/**
  * @file   main.c
  * @brief  Testa o preenchimento de matriz escrito em assembly
  */

#define LINES   3
#define COLUMNS 4

/* Função escrita em matriz.s */
void matriz(int lines, int columns, int a, int b, int *p);

/* Global para o depurador sempre encontrar os valores na memória */
int result[LINES][COLUMNS];

/**
  * @brief  Preenche a matriz com result[i][j] = 10 * i + j.
  * @retval Não retorna
  */
int main(void)
{
  matriz(LINES, COLUMNS, 10, 1, &result[0][0]);

  while (1)
  {
  }
}
