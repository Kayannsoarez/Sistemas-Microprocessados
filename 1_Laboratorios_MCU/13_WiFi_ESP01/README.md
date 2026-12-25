# 13 - Wi-Fi com ESP-01

Procura as redes Wi-Fi próximas e mostra no display.

## Objetivo
Conversar com um módulo Wi-Fi por comandos AT pela UART e interpretar as respostas.

## Como funciona
O ESP-01 recebe comandos em texto e responde em texto:

| Comando | Função |
|---|---|
| `AT` | Verifica se o módulo responde |
| `AT+CWMODE=1` | Coloca no modo estação |
| `AT+CWLAP` | Lista as redes próximas |

Cada rede chega em uma linha como esta:

```
+CWLAP:(3,"Casa",-41,"aa:bb:cc:dd:ee:ff",11)
```

O `esp01.c` retira o nome e o sinal. O sinal é dado em dBm: quanto mais perto de zero, mais forte.

A tela mostra até **7 redes**, com as 16 primeiras letras do nome. Redes ocultas ficam de fora. A busca se repete depois de 10 s.

Se o módulo não responder em três tentativas, a tela mostra `ESP-01 sem resposta`.

**Otimização:** sem otimização, o programa passa dos 16 KB da flash. Por isso a configuração Debug deste lab usa `-Os`.

## Ligação
| ESP-01 | Ligação |
|---|---|
| RX | PA2 (TX) |
| TX | PA3 (RX) |
| VCC e CH_PD (EN) | 3,3 V de uma fonte de pelo menos 300 mA |
| GND | GND da fonte **e** GND da placa |

O ESP-01 não aceita 5 V. O módulo precisa estar com o firmware AT em 115200 bps, que é o de fábrica.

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
Já está pronta no arquivo `13_WiFi_ESP01.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA2 e PA3 | USART1 (TX e RX), 115200 bps |
| NVIC | USART1 global interrupt ligada |
| PA9 e PA10 | I2C1 (SCL e SDA), 100 kHz |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `Core/Src/esp01.c` e `Core/Inc/esp01.h` | Comandos AT e leitura das respostas |
| `Core/Src/uart_rx.c` e `Core/Inc/uart_rx.h` | Recepção por interrupção, com fila |
| `Core/Src/oled.c` e `Core/Inc/oled.h` | Comandos do display |
| `Core/Inc/oled_font.h` | Desenho das letras, de 5x7 pontos |
| `13_WiFi_ESP01.ioc` | Configuração dos pinos e do clock |
| `Core/` | Também contém o código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
```
Redes Wi-Fi       dBm
Casa              -41
Rede do Vizinho   -67
```
