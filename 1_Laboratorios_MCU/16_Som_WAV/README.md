# 16 - Som WAV

Toca um som gravado na memória do chip.

## Objetivo
Converter um arquivo WAV em uma tabela em C e tocar com a rede R2R do lab 15.

## Como funciona
O som é um vetor com 7600 amostras de 8 bits, a 8000 por segundo: quase 1 segundo de campainha. O TIM3 gera 8000 interrupções por segundo (48 MHz / 6000), e cada uma envia uma amostra. No fim, o timer para, e o som repete depois de 2 s.

### Como trocar o som
1. Salve o som como **WAV PCM, mono, 8 bits, 8000 Hz**. O Audacity faz isso.
2. Na pasta `Sound`, compile o conversor no computador e gere a tabela:

```
gcc -o wav2c wav2c.c
./wav2c som.wav ../Core/Src/sound.c
```

3. Compile e grave o projeto de novo.

O som divide os 16 KB da flash com o programa. O limite é de cerca de **1 segundo** (8000 amostras).

## Ligação
| Placa | Rede R2R |
|---|---|
| PA0 | Bit 0, o menos significativo |
| PA1 a PA6 | Bits 1 a 6 |
| PA7 | Bit 7, o mais significativo |
| GND | GND |

Em cada bit, um resistor de **2R** liga o pino a um nó. Um resistor de **R** liga cada nó ao seguinte. O nó do bit 0 tem mais um resistor de **2R** para o GND, e a saída é o nó do bit 7. Valores comuns: R = 10 kΩ e 2R = 20 kΩ.

```
GND --[2R]--+--[R]--+--[R]--+-- ... --+--[R]--+---- saída
            |       |       |         |       |
           [2R]    [2R]    [2R]      [2R]    [2R]
            |       |       |         |       |
           PA0     PA1     PA2       PA6     PA7
```

A saída da rede R2R não tem força para um alto-falante. Ligue-a a um amplificador (PAM8403 ou LM386), com um capacitor de 1 µF em série.

Para gravar, ligue o ST-Link V2 à placa:

| ST-Link | Placa |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| SWDIO | PA13 |
| SWCLK | PA14 |

## Configuração no STM32CubeIDE
Já está pronta no arquivo `16_Som_WAV.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA0 a PA7 | GPIO_Output, nomes `R2R_0` a `R2R_7` |
| TIM3 | Internal Clock, Prescaler 0, Period 5999 |
| NVIC | TIM3 global interrupt ligada |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `Core/Src/sound.c` e `Core/Inc/sound.h` | Amostras do som |
| `Core/Src/r2r.c` e `Core/Inc/r2r.h` | Escrita nos 8 pinos |
| `Sound/sound.wav` | Som original |
| `Sound/wav2c.c` | Conversor de WAV para C, que roda no computador |
| `16_Som_WAV.ioc` | Configuração dos pinos e do clock |
| `Core/` | Também contém o código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
A campainha toca, fica 2 s em silêncio e repete.
