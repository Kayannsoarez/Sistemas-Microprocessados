# 15 - Senoide com R2R

Gera uma senoide de 100 Hz com 8 pinos e resistores.

## Objetivo
Construir um conversor digital-analógico (DAC) com uma rede R2R.

## Como funciona
O chip não tem DAC. A rede R2R soma os 8 pinos com pesos diferentes e transforma um número em tensão:

```
tensão = 3,3 V x valor / 256
```

O vetor `SINE_TABLE` guarda uma volta da senoide em 64 pontos. O TIM3 gera 6400 interrupções por segundo (48 MHz / 7500), e cada uma envia o próximo ponto: 6400 / 64 = **100 Hz**.

Os 8 pinos mudam juntos, com uma única escrita no registrador `BSRR`. Assim não aparecem valores errados entre um ponto e outro.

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

Para gravar, ligue o ST-Link V2 à placa:

| ST-Link | Placa |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| SWDIO | PA13 |
| SWCLK | PA14 |

## Configuração no STM32CubeIDE
Já está pronta no arquivo `15_Senoide_R2R.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA0 a PA7 | GPIO_Output, nomes `R2R_0` a `R2R_7` |
| TIM3 | Internal Clock, Prescaler 0, Period 7499 |
| NVIC | TIM3 global interrupt ligada |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `Core/Src/r2r.c` e `Core/Inc/r2r.h` | Escrita nos 8 pinos |
| `15_Senoide_R2R.ioc` | Configuração dos pinos e do clock |
| `Core/` | Também contém o código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
No osciloscópio, a saída mostra uma senoide de 100 Hz, entre 0 e 3,3 V, formada por pequenos degraus.
