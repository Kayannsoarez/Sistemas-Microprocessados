/**
  * @file   main.c
  * @brief  Testa o Fibonacci e o fatorial escritos em assembly
  */

/* Funções escritas em fibonacci.s e fatorial.s */
unsigned long fibonacci(unsigned short n);
unsigned long fatorial(unsigned char n);

/* Globais e volatile para o depurador sempre encontrar os valores na memória */
volatile unsigned long fibonacci_result;
volatile unsigned long fatorial_result;

/**
  * @brief  Chama as funções e guarda os resultados.
  * @retval Não retorna
  */
int main(void)
{
  fibonacci_result = fibonacci(10);
  fatorial_result = fatorial(5);

  while (1)
  {
  }
}
