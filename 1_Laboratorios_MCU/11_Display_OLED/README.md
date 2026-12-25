# 11 - Display OLED

Escreve textos em um display OLED de 128x64 pontos.

## Objetivo
Controlar um display com o chip SSD1306 pelo barramento I2C.

## Como funciona
O display tem 8 linhas de 128 colunas. Cada byte enviado acende uma coluna de 8 pontos.

| Função | O que faz |
|---|---|
| `Oled_Init()` | Configura e limpa o display |
| `Oled_Clear()` | Apaga a tela |
| `Oled_WriteText()` | Escreve letras normais, até 21 por linha |
| `Oled_WriteBigText()` | Escreve letras com o dobro do tamanho, até 10 por linha |
| `Oled_DrawBar()` | Desenha uma barra horizontal |

As letras vão direto para o display, sem uma cópia da tela na RAM. A cópia ocuparia 1 KB dos 4 KB do chip.

O endereço usado é o **0x3C**, o mais comum. Se o seu módulo usa 0x3D, mude `OLED_ADDRESS` no `oled.c`.

## Ligação
| Display OLED | Placa |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| SCL | PA9 |
| SDA | PA10 |

Os módulos comuns já têm os resistores de pull-up do I2C.

Para gravar, ligue o ST-Link V2 à placa:

| ST-Link | Placa |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| SWDIO | PA13 |
| SWCLK | PA14 |

## Configuração no STM32CubeIDE
Já está pronta no arquivo `11_Display_OLED.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA9 e PA10 | I2C1 (SCL e SDA), 100 kHz |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `Core/Src/oled.c` e `Core/Inc/oled.h` | Comandos do display |
| `Core/Inc/oled_font.h` | Desenho das letras, de 5x7 pontos |
| `11_Display_OLED.ioc` | Configuração dos pinos e do clock |
| `Core/` | Também contém o código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
O display mostra `STM32F030F4P6`, `Hello World!` e, em letras grandes, há quantos segundos a placa está ligada.
