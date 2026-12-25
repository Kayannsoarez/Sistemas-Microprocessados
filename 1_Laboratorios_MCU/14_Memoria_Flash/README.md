# 14 - Memória Flash

Guarda uma mensagem na memória W25Q32, que não se perde ao desligar.

## Objetivo
Ler, apagar e gravar uma memória flash externa pelo barramento SPI.

## Como funciona
Uma memória flash só grava em espaço apagado. Por isso, salvar a mensagem tem estas etapas:

1. Liberar a escrita (comando `0x06`).
2. Apagar o setor de 4 KB (`0x20`).
3. Esperar a memória terminar (`0x05`).
4. Liberar a escrita de novo e gravar a mensagem (`0x02`).
5. Esperar e ler de volta (`0x03`).

Ao ligar, o programa confere a identificação da memória (`EF 40 16`) e mostra a mensagem guardada. A mensagem tem até **63 letras**, e o Backspace apaga a última.

## Ligação
| W25Q32 | Placa |
|---|---|
| CS | PA4 |
| CLK | PA5 |
| DO | PA6 |
| DI | PA7 |
| VCC | 3,3 V |
| GND | GND |

Se o módulo tiver os pinos WP e HOLD, ligue os dois em 3,3 V.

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
Já está pronta no arquivo `14_Memoria_Flash.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PA5, PA6 e PA7 | SPI1 Full-Duplex Master, 8 bits, 12 Mbit/s |
| PA4 | GPIO_Output, nome `FLASH_CS`, começa em nível alto |
| PA9 e PA10 | USART1 (TX e RX), 115200 bps |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `Core/Src/w25q32.c` e `Core/Inc/w25q32.h` | Comandos da memória |
| `14_Memoria_Flash.ioc` | Configuração dos pinos e do clock |
| `Core/` | Também contém o código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
```
Memoria flash W25Q32
Nenhuma mensagem gravada
Digite a nova mensagem e aperte Enter: ola mundo
Mensagem gravada: ola mundo
```

Desligue e ligue a placa: a mensagem aparece de novo.
