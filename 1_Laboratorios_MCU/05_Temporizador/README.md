# 05 - Temporizador

O LED pisca com um timer, sem usar `HAL_Delay`.

## Objetivo
Configurar um timer do chip para gerar uma interrupção em intervalos exatos.

## Como funciona
O TIM14 conta sozinho, sem ocupar o processador. O intervalo vem de dois valores:

| Parâmetro | Resultado |
|---|---|
| Prescaler = 47999 | 48 MHz / 48000 = 1 contagem por milissegundo |
| Period = 499 | 500 contagens = 500 ms |

A cada 500 ms, a interrupção chama `HAL_TIM_PeriodElapsedCallback()`, que inverte o LED. No resto do tempo o processador dorme com `__WFI()`.

Diferente do `HAL_Delay` do lab 01, aqui o tempo gasto pelo resto do programa não atrasa a piscada.

## Ligação
Nenhum componente externo. O LED já está na placa, no pino **PB1**, e acende em nível baixo.

Para gravar, ligue o ST-Link V2 à placa:

| ST-Link | Placa |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| SWDIO | PA13 |
| SWCLK | PA14 |

## Configuração no STM32CubeIDE
Já está pronta no arquivo `05_Temporizador.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| TIM14 | Ativado, Prescaler 47999, Period 499 |
| NVIC | TIM14 global interrupt ligada |
| PB1 | GPIO_Output, nome `LED`, começa em nível alto |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `05_Temporizador.ioc` | Configuração dos pinos e do clock |
| `Core/` | Código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
O LED pisca uma vez por segundo: 500 ms aceso e 500 ms apagado.
