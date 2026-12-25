# 03 - Interrupção Externa

O botão inverte o LED por interrupção, sem o programa ficar lendo o pino.

## Objetivo
Usar uma interrupção externa (EXTI) e deixar o processador dormindo enquanto nada acontece.

## Como funciona
No lab 02, o programa lê o botão o tempo todo. Aqui, o próprio pino avisa quando muda de nível:

1. O PA0 muda de nível e gera a interrupção `EXTI0_1`.
2. A HAL chama `HAL_GPIO_EXTI_Callback()`.
3. A função inverte o LED, se for um aperto.

**Repique (bounce):** o contato do botão vibra por alguns milissegundos, e cada vibração gera uma interrupção. Só vale a primeira borda depois de **50 ms sem nenhuma outra**.

**Economia de energia:** o laço principal só executa `__WFI()`, que faz o processador dormir até a próxima interrupção.

## Ligação
| Componente | Placa |
|---|---|
| Botão, um lado | PA0 |
| Botão, outro lado | GND |

Não precisa de resistor. O LED já está na placa, no pino **PB1**, e acende em nível baixo.

Para gravar, ligue o ST-Link V2 à placa:

| ST-Link | Placa |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| SWDIO | PA13 |
| SWCLK | PA14 |

## Configuração no STM32CubeIDE
Já está pronta no arquivo `03_Interrupcao_Externa.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA0 | GPIO_EXTI0, nome `BUTTON`, bordas de subida e descida, com Pull-up |
| PB1 | GPIO_Output, nome `LED`, começa em nível alto |
| NVIC | EXTI line 0 and 1 ligada |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `03_Interrupcao_Externa.ioc` | Configuração dos pinos e do clock |
| `Core/` | Código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
O LED começa apagado e muda de estado no instante em que o botão é apertado. Soltar ou segurar o botão não muda nada.
