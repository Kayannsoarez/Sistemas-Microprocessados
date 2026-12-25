/**
  * @file   main.c
  * @brief  Testa a soma de vetores escrita em assembly
  */

#define VECTOR_SIZE 5

/* Função escrita em soma.s */
void soma(int *p1, int *p2, int n);

/* Globais para o depurador sempre encontrar os valores na memória */
int first[VECTOR_SIZE] = {1, 2, 3, 4, 5};
int second[VECTOR_SIZE] = {10, 20, 30, 40, -50};

/**
  * @brief  Soma os dois vetores e guarda o resultado em first.
  * @retval Não retorna
  */
int main(void)
{
  soma(first, second, VECTOR_SIZE);

  while (1)
  {
  }
}
