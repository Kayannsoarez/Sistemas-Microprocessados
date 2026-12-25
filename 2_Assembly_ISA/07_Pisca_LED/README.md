# 07 - Pisca LED

O Hello World dos microcontroladores, todo em assembly do Cortex-M0 e sem nenhum arquivo da ST.

## Objetivo
Entender o que acontece desde que o chip liga até o LED piscar, sem nada escondido por bibliotecas.

## Como funciona
1. **Ao ligar**, o processador lê a tabela de vetores no início da flash: o 1º valor é o início da pilha e o 2º é o endereço do `Reset_Handler`.
2. **Clock:** o programa liga o clock da porta B em `RCC_AHBENR`. Sem isso, a porta não responde.
3. **Pino:** configura o PB1 como saída em `GPIOB_MODER`.
4. **Laço:** inverte o PB1 em `GPIOB_ODR` e espera meio segundo.

A espera conta voltas. O chip liga a 8 MHz e cada volta gasta 4 ciclos (1 do `subs` e 3 do `bne`):

```
1.000.000 voltas x 4 ciclos / 8.000.000 Hz = 0,5 s
```

## Ligação
O LED já está na placa, no pino **PB1**. Ele acende em nível baixo.

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `blink.s` | Programa completo, com a tabela de vetores |
| `stm32f030f4.ld` | Mapa de memória do STM32F030F4P6 |
| `Makefile` | Compilação |

## Como compilar
Precisa do `arm-none-eabi-gcc` no PATH.

```
mingw32-make
```

No Linux, use `make`. O programa é gerado em `build/pisca_led.elf`.

## Resultado esperado
O LED fica meio segundo apagado e meio segundo aceso. O programa ocupa só 80 bytes da flash.
