# 02 - Botão

Cada aperto do botão acende ou apaga o LED da placa.

## Objetivo
Ler um pino como entrada (GPIO) e tratar o repique do botão.

## Como funciona
**Pull-up:** o PA0 usa o resistor interno do chip, que mantém o pino em nível alto. O botão liga o pino ao GND, então:

| Botão | Nível no PA0 |
|---|---|
| Solto | Alto (1) |
| Apertado | Baixo (0) |

**Repique (bounce):** o contato do botão vibra por alguns milissegundos ao ser apertado ou solto. Sem tratamento, um aperto poderia contar como vários.

A função `Button_WasPressed()` só aceita o novo estado se o pino ficar **20 ms sem mudar**. Ela devolve `true` uma única vez por aperto, mesmo que o botão continue apertado.

O programa não usa `HAL_Delay`. Ele compara o tempo com `HAL_GetTick()`, então o processador não fica parado esperando.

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
Já está pronta no arquivo `02_Botao.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA0 | GPIO_Input, nome `BUTTON`, com Pull-up |
| PB1 | GPIO_Output, nome `LED`, começa em nível alto |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `02_Botao.ioc` | Configuração dos pinos e do clock |
| `Core/` | Código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
O LED começa apagado. Cada aperto do botão muda o estado dele: acende no primeiro, apaga no segundo, e assim por diante. Segurar o botão não muda nada.
