# Sistemas Microprocessados

Repositório de práticas da disciplina **TI0144 - Sistemas Microprocessados**, feitas com o microcontrolador **STM32F030F4P6**.

São 30 laboratórios, divididos em duas partes. Cada pasta é independente e tem um README com a explicação, os arquivos e como rodar.

## O microcontrolador

| Item | Valor |
|---|---|
| Processador | ARM Cortex-M0, até 48 MHz |
| Memória flash | 16 KB |
| Memória RAM | 4 KB |
| Placa | GreenPill, com LED no pino PB1 |
| Gravador | ST-Link V2 |

## 1. Laboratórios de MCU

Programas em C com a biblioteca HAL. Cada lab é um projeto do **STM32CubeIDE**.

| Lab | O que faz | Assunto |
|---|---|---|
| [01 - Hello World](1_Laboratorios_MCU/01_Hello_World) | Pisca o LED da placa | GPIO |
| [02 - Botão](1_Laboratorios_MCU/02_Botao) | Acende e apaga o LED a cada aperto | GPIO, repique |
| [03 - Interrupção Externa](1_Laboratorios_MCU/03_Interrupcao_Externa) | Inverte o LED assim que o botão é apertado | EXTI |
| [04 - Código Morse](1_Laboratorios_MCU/04_Codigo_Morse) | Pisca "SOS" no LED | GPIO, tabelas |
| [05 - Temporizador](1_Laboratorios_MCU/05_Temporizador) | Pisca o LED em intervalos exatos | Timer |
| [06 - Servo Motor](1_Laboratorios_MCU/06_Servo_Motor) | Gira um servo de 0 a 180 graus | PWM |
| [07 - Terminal UART](1_Laboratorios_MCU/07_Terminal_UART) | Controla o LED com comandos do computador | UART |
| [08 - Teclado Matricial](1_Laboratorios_MCU/08_Teclado_Matricial) | Mostra no computador as teclas de um teclado 4x4 | GPIO, varredura |
| [09 - Leitura Analógica](1_Laboratorios_MCU/09_Leitura_Analogica) | Lê a tensão de um potenciômetro | ADC |
| [10 - ADC com DMA](1_Laboratorios_MCU/10_ADC_com_DMA) | Calcula a média de 64 leituras | ADC, DMA |
| [11 - Display OLED](1_Laboratorios_MCU/11_Display_OLED) | Escreve textos em um display | I2C |
| [12 - Voltímetro com OLED](1_Laboratorios_MCU/12_Voltimetro_OLED) | Mede de 0 a 3,3 V e mostra no display | ADC, I2C |
| [13 - Wi-Fi com ESP-01](1_Laboratorios_MCU/13_WiFi_ESP01) | Mostra as redes Wi-Fi próximas | UART, I2C |
| [14 - Memória Flash](1_Laboratorios_MCU/14_Memoria_Flash) | Guarda uma mensagem que não se perde ao desligar | SPI |
| [15 - Senoide com R2R](1_Laboratorios_MCU/15_Senoide_R2R) | Gera uma senoide de 100 Hz com resistores | Timer, DAC |
| [16 - Som WAV](1_Laboratorios_MCU/16_Som_WAV) | Toca um som gravado no chip | Timer, DAC |
| [17 - Watchdog](1_Laboratorios_MCU/17_Watchdog) | Reinicia a placa quando o programa trava | IWDG |

## 2. Assembly e ISA

Funções em assembly do Cortex-M0 e a construção de um pequeno processador que executa as mesmas instruções. ISA é o conjunto de instruções do processador. Cada lab usa um `Makefile`.

| Lab | O que faz | Linguagem |
|---|---|---|
| [01 - Primeira Função](2_Assembly_ISA/01_Primeira_Funcao) | Soma dois números | Assembly, C |
| [02 - Decisões e Laços](2_Assembly_ISA/02_Decisoes_Lacos) | Usa `if`, `while` e as flags | Assembly, C |
| [03 - Fibonacci e Fatorial](2_Assembly_ISA/03_Fibonacci_Fatorial) | Calcula as duas funções com laços | Assembly, C |
| [04 - Soma de Vetores](2_Assembly_ISA/04_Soma_Vetores) | Soma dois vetores | Assembly, C |
| [05 - Manipulação de Bits](2_Assembly_ISA/05_Manipulacao_Bits) | Liga, desliga, inverte e lê bits | Assembly, C |
| [06 - Matriz](2_Assembly_ISA/06_Matriz) | Preenche uma matriz e recebe 5 parâmetros | Assembly, C |
| [07 - Pisca LED](2_Assembly_ISA/07_Pisca_LED) | Pisca o LED sem nenhum arquivo da ST | Assembly |
| [08 - C x Assembly](2_Assembly_ISA/08_C_x_Assembly) | Compara a mesma função nas duas linguagens | Assembly, C |
| [09 - Decodificador de Instruções](2_Assembly_ISA/09_Decodificador_Instrucoes) | Transforma código de máquina em assembly, no computador | C |
| [10 - ALU](2_Assembly_ISA/10_ALU) | Faz as contas do processador | SystemVerilog |
| [11 - Banco de Registradores](2_Assembly_ISA/11_Banco_Registradores) | Guarda os 16 registradores | SystemVerilog |
| [12 - Mini Processador](2_Assembly_ISA/12_Mini_Processador) | Executa instruções reais e calcula o Fibonacci | SystemVerilog |
| [13 - Instrução CMP](2_Assembly_ISA/13_Instrucao_CMP) | Acrescenta uma instrução ao processador | SystemVerilog |

## Ferramentas

| Ferramenta | Onde é usada |
|---|---|
| STM32CubeIDE | Todos os labs da parte 1 |
| `arm-none-eabi-gcc` e `make` | Labs 01 a 08 da parte 2 (nos labs 12 e 13, só para mudar o programa do processador) |
| GCC do computador e `make` | Lab 09 da parte 2 |
| Icarus Verilog e `make` | Labs 10 a 13 da parte 2 |
