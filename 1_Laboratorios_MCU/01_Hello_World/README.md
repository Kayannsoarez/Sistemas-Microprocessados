# 01 - Hello World

O primeiro programa de um microcontrolador: piscar um LED. O LED da placa pisca uma vez por segundo.

## Objetivo
Criar o primeiro projeto no STM32CubeIDE e controlar um pino como saída (GPIO).

## Como funciona
O laço principal faz duas coisas, sem parar:

```c
HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
HAL_Delay(HALF_PERIOD_MS);
```

1. Inverte o pino do LED.
2. Espera 500 ms.

São 500 ms aceso e 500 ms apagado, o que dá 1 Hz.

## Ligação
O LED já está na placa, no pino **PB1**. Ele acende em nível baixo, então o pino começa em nível alto, com o LED apagado.

Para gravar, ligue o ST-Link V2 à placa:

| ST-Link | Placa |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| SWDIO | PA13 |
| SWCLK | PA14 |

## Configuração no STM32CubeIDE
Já está pronta no arquivo `01_Hello_World.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PB1 | GPIO_Output, nome `LED`, começa em nível alto |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `01_Hello_World.ioc` | Configuração dos pinos e do clock |
| `Core/` | Código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
O LED da placa pisca uma vez por segundo.
