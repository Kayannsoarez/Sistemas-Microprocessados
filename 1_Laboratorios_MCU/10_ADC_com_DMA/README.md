# 10 - ADC com DMA

Lê a tensão com o DMA e mostra a média de 64 leituras.

## Objetivo
Usar o DMA para guardar as leituras do ADC sem ocupar o processador.

## Como funciona
No lab 09, o processador inicia cada conversão e espera. Aqui tudo acontece sozinho:

1. O ADC converte sem parar (modo contínuo).
2. O DMA copia cada resultado para o vetor `samples`.
3. No fim do vetor, o DMA volta ao começo (modo circular).

O programa só calcula a média das 64 posições a cada 500 ms. A média reduz o ruído da leitura.

## Ligação
| Potenciômetro (10 kΩ) | Placa |
|---|---|
| Um lado | 3,3 V |
| Meio | PA0 |
| Outro lado | GND |

**Nunca ligue mais de 3,3 V no PA0.**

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
Já está pronta no arquivo `10_ADC_com_DMA.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA0 | ADC_IN0 |
| ADC | 12 bits, Continuous Conversion e DMA Continuous Requests ligados |
| DMA1 Channel 1 | ADC, modo Circular, Half Word |
| NVIC | DMA1 channel 1 interrupt ligada |
| PA9 e PA10 | USART1 (TX e RX), 115200 bps |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `10_ADC_com_DMA.ioc` | Configuração dos pinos e do clock |
| `Core/` | Código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
Os valores mudam ao girar o potenciômetro:

```
Media de 64 leituras: 1241   Tensao: 1000 mV
Media de 64 leituras: 2048   Tensao: 1650 mV
```
