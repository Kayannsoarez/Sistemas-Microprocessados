# 09 - Leitura Analógica

Lê a tensão de um potenciômetro e envia ao computador.

## Objetivo
Converter uma tensão em número com o ADC de 12 bits.

## Como funciona
O ADC transforma a tensão do PA0 em um número de 0 a 4095:

```
tensão (mV) = leitura x 3300 / 4095
```

O programa calibra o ADC ao ligar. Depois, a cada 500 ms, inicia uma conversão, espera terminar e envia o resultado.

A conta considera a alimentação em exatos 3,3 V. Se ela for um pouco diferente, a tensão mostrada muda na mesma proporção.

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
Já está pronta no arquivo `09_Leitura_Analogica.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA0 | ADC_IN0 |
| ADC | 12 bits, Sampling Time de 239,5 ciclos |
| PA9 e PA10 | USART1 (TX e RX), 115200 bps |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `09_Leitura_Analogica.ioc` | Configuração dos pinos e do clock |
| `Core/` | Código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
Os valores mudam ao girar o potenciômetro:

```
ADC:    0   Tensao:    0 mV
ADC: 1241   Tensao: 1000 mV
ADC: 4095   Tensao: 3300 mV
```
