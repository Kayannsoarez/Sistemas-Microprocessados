/**
  * @file   uart_rx.c
  * @brief  Recepção da UART por interrupção, com fila
  */

#include "uart_rx.h"

#define QUEUE_SIZE 128U   /* potência de 2, para o índice voltar ao início com um AND */

static UART_HandleTypeDef *rx_uart;
static uint8_t received;                    /* byte que a HAL está recebendo */
static volatile char queue[QUEUE_SIZE];
static volatile uint32_t write_index;       /* só a interrupção altera */
static volatile uint32_t read_index;        /* só o programa principal altera */

/**
  * @brief  Começa a receber.
  * @param  huart: UART já configurada, com a interrupção ligada
  * @retval HAL_OK se a recepção começou
  */
HAL_StatusTypeDef UartRx_Start(UART_HandleTypeDef *huart)
{
  rx_uart = huart;
  return HAL_UART_Receive_IT(rx_uart, &received, 1);
}

/**
  * @brief  Retira um caractere da fila, sem esperar.
  * @param  character: recebe o caractere
  * @retval true se havia um caractere
  */
bool UartRx_Read(char *character)
{
  if (read_index == write_index)
  {
    return false;
  }
  *character = queue[read_index];
  read_index = (read_index + 1U) & (QUEUE_SIZE - 1U);
  return true;
}

/**
  * @brief  Chamada pela interrupção a cada byte. Guarda na fila e espera o próximo.
  * @param  huart: UART que recebeu
  * @retval Nenhum
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  uint32_t next = (write_index + 1U) & (QUEUE_SIZE - 1U);

  /* Com a fila cheia, o byte é descartado */
  if (next != read_index)
  {
    queue[write_index] = (char)received;
    write_index = next;
  }
  HAL_UART_Receive_IT(huart, &received, 1);
}

/**
  * @brief  Chamada pela HAL em caso de erro na linha. Volta a receber.
  * @param  huart: UART com erro
  * @retval Nenhum
  */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
  HAL_UART_Receive_IT(huart, &received, 1);
}
