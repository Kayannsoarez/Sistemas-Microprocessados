# 06 - Servo Motor

Um servo motor gira de 0 a 180 graus e volta, sem parar.

## Objetivo
Gerar um sinal PWM com um timer e controlar a posição de um servo.

## Como funciona
O servo recebe um pulso a cada **20 ms** (50 Hz). A largura do pulso define o ângulo:

| Pulso | Ângulo |
|---|---|
| 500 µs | 0° |
| 1450 µs | 90° |
| 2400 µs | 180° |

O TIM3 conta 1 a cada microssegundo (48 MHz / 48) e reinicia em 20000, o que dá os 20 ms. A função `Servo_SetAngle()` converte o ângulo na largura do pulso.

O programa avança 1 grau a cada 15 ms e para meio segundo em cada ponta.

Se o servo forçar no fim do curso, ajuste `MIN_PULSE_US` e `MAX_PULSE_US` no `servo.c`. Os limites mudam um pouco entre modelos.

## Ligação
| Servo (SG90) | Ligação |
|---|---|
| Sinal (laranja) | PA6 |
| Alimentação (vermelho) | 5 V de uma fonte externa |
| GND (marrom) | GND da fonte **e** GND da placa |

Não alimente o servo pelos 3,3 V da placa: o motor consome mais do que o regulador fornece.

Para gravar, ligue o ST-Link V2 à placa:

| ST-Link | Placa |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| SWDIO | PA13 |
| SWCLK | PA14 |

## Configuração no STM32CubeIDE
Já está pronta no arquivo `06_Servo_Motor.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| TIM3 | Channel 1 em PWM Generation CH1, Prescaler 47, Period 19999, Pulse 500 |
| PA6 | TIM3_CH1 |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `Core/Src/servo.c` e `Core/Inc/servo.h` | Controle do servo |
| `06_Servo_Motor.ioc` | Configuração dos pinos e do clock |
| `Core/` | Também contém o código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
O servo vai de 0 a 180 graus em cerca de 3 s, para meio segundo, volta e repete.
