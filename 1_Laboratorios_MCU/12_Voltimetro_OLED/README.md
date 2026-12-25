# 12 - Voltímetro com OLED

Mede uma tensão de 0 a 3,3 V e mostra no display.

## Objetivo
Juntar o ADC (lab 09) e o display OLED (lab 11) em um instrumento.

## Como funciona
A cada 200 ms, o programa:

1. Faz 16 leituras do ADC e calcula a média, para reduzir o ruído.
2. Converte a média para milivolts.
3. Mostra a tensão com duas casas decimais e uma barra proporcional: a tela inteira vale 3,3 V.

A conta considera a alimentação em exatos 3,3 V.

## Ligação
| Potenciômetro (10 kΩ) | Placa |
|---|---|
| Um lado | 3,3 V |
| Meio | PA0 |
| Outro lado | GND |

**Nunca ligue mais de 3,3 V no PA0.**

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
Já está pronta no arquivo `12_Voltimetro_OLED.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA0 | ADC_IN0 |
| ADC | 12 bits, Sampling Time de 239,5 ciclos |
| PA9 e PA10 | I2C1 (SCL e SDA), 100 kHz |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `Core/Src/oled.c` e `Core/Inc/oled.h` | Comandos do display |
| `Core/Inc/oled_font.h` | Desenho das letras, de 5x7 pontos |
| `12_Voltimetro_OLED.ioc` | Configuração dos pinos e do clock |
| `Core/` | Também contém o código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
O número e a barra acompanham o potenciômetro, de `0.00 V` até `3.30 V`.
