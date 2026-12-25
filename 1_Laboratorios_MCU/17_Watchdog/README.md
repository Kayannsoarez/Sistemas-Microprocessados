# 17 - Watchdog

A placa se reinicia sozinha quando o programa trava.

## Objetivo
Usar o watchdog (IWDG) para recuperar o sistema de um travamento.

## Como funciona
O watchdog é um contador independente. O programa precisa avisar que está vivo com `HAL_IWDG_Refresh()`. Se passar cerca de **2 s** sem o aviso, o chip reinicia.

| Situação | LED |
|---|---|
| Programa normal | Muda a cada 500 ms |
| Programa travado | Parado |
| Logo depois do reinício | Pisca rápido por 2 s |

O botão simula o defeito: ele prende o programa em um laço infinito. Ao reiniciar, o programa lê a causa do reset e, se foi o watchdog, avisa com a piscada rápida.

O tempo de 2 s vem de 40 kHz / 32 = 1250 contagens por segundo, com o contador em 2500. O oscilador do watchdog é pouco preciso, então o tempo real varia entre 1,6 e 2,7 s.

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
Já está pronta no arquivo `17_Watchdog.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| IWDG | Ativado, Prescaler 32, Reload 2499 |
| PA0 | GPIO_Input, nome `BUTTON`, com Pull-up |
| PB1 | GPIO_Output, nome `LED`, começa em nível alto |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `17_Watchdog.ioc` | Configuração dos pinos e do clock |
| `Core/` | Código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
1. O LED pisca devagar.
2. Segure o botão por meio segundo: o LED para.
3. Em cerca de 2 s a placa reinicia, o LED pisca rápido por 2 s e volta ao normal.
