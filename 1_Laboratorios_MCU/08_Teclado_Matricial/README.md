# 08 - Teclado Matricial

Cada tecla de um teclado 4x4 aparece no computador.

## Objetivo
Ler 16 teclas com apenas 8 pinos, por varredura de linhas e colunas.

## Como funciona
As teclas ligam uma linha a uma coluna. A varredura funciona assim:

1. O programa coloca **uma linha** em nível baixo.
2. Lê as 4 colunas, que têm pull-up. A coluna em nível baixo indica a tecla apertada.
3. Repete com a linha seguinte.

As linhas são saídas **open-drain**: elas só puxam para o GND. Assim, apertar duas teclas juntas não causa curto entre os pinos.

**Repique (bounce):** a tecla só vale depois de **20 ms sem mudar**. `Keypad_GetKey()` devolve cada aperto uma única vez.

## Ligação
| Teclado | Placa |
|---|---|
| Linhas 1 a 4 | PA0 a PA3 |
| Colunas 1 a 4 | PA4 a PA7 |

Use um adaptador USB-serial de **3,3 V**:

| Adaptador USB-serial | Placa |
|---|---|
| RX | PA9 (TX) |
| TX | PA10 (RX) |
| GND | GND |

No computador, abra um terminal serial (PuTTY, por exemplo) na porta do adaptador, em **115200 bps**, 8 bits, sem paridade.

Para gravar, ligue o ST-Link V2 à placa:

| ST-Link | Placa |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| SWDIO | PA13 |
| SWCLK | PA14 |

## Configuração no STM32CubeIDE
Já está pronta no arquivo `08_Teclado_Matricial.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA0 a PA3 | GPIO_Output Open Drain, nomes `ROW1` a `ROW4`, começam em nível alto |
| PA4 a PA7 | GPIO_Input com Pull-up, nomes `COLUMN1` a `COLUMN4` |
| PA9 e PA10 | USART1 (TX e RX), 115200 bps |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `Core/Src/keypad.c` e `Core/Inc/keypad.h` | Varredura do teclado |
| `08_Teclado_Matricial.ioc` | Configuração dos pinos e do clock |
| `Core/` | Também contém o código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
Uma linha para cada tecla apertada:

```
Teclado matricial 4x4
Tecla: 5
Tecla: A
Tecla: #
```
