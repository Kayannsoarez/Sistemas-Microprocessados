# 07 - Terminal UART

O computador liga e desliga o LED com comandos digitados.

## Objetivo
Receber e enviar textos pela UART, usando interrupção e fila.

## Como funciona
**Recepção:** cada caractere que chega gera uma interrupção, que o guarda em uma fila de 128 posições (`uart_rx.c`). Assim nada se perde enquanto o programa responde.

**Terminal:** o laço principal retira os caracteres da fila, mostra cada um de volta e monta a linha (`terminal.c`). No Enter, a linha é comparada com a tabela de comandos:

| Comando | Ação |
|---|---|
| `led on` | Acende o LED |
| `led off` | Apaga o LED |
| `status` | Mostra o estado do LED |

O Backspace apaga a última letra. Para criar um comando, basta uma nova linha na tabela `COMMANDS`.

## Ligação
Use um adaptador USB-serial de **3,3 V**:

| Adaptador USB-serial | Placa |
|---|---|
| RX | PA9 (TX) |
| TX | PA10 (RX) |
| GND | GND |

O LED já está na placa, no pino **PB1**, e acende em nível baixo.

No computador, abra um terminal serial (PuTTY, por exemplo) na porta do adaptador, em **115200 bps**, 8 bits, sem paridade.

Para gravar, ligue o ST-Link V2 à placa:

| ST-Link | Placa |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| SWDIO | PA13 |
| SWCLK | PA14 |

## Configuração no STM32CubeIDE
Já está pronta no arquivo `07_Terminal_UART.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA9 e PA10 | USART1 (TX e RX), 115200 bps |
| NVIC | USART1 global interrupt ligada |
| PB1 | GPIO_Output, nome `LED`, começa em nível alto |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `Core/Src/terminal.c` e `Core/Inc/terminal.h` | Comandos do terminal |
| `Core/Src/uart_rx.c` e `Core/Inc/uart_rx.h` | Recepção por interrupção, com fila |
| `07_Terminal_UART.ioc` | Configuração dos pinos e do clock |
| `Core/` | Também contém o código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
```
Terminal do STM32F030F4P6
Comandos: led on, led off, status
> led on
LED ligado
> status
LED ligado
> abc
Comando desconhecido. Use: led on, led off ou status
>
```
