# 05 - Manipulação de Bits

Seis funções em assembly do Cortex-M0 para ligar, desligar, inverter e ler bits.

## Objetivo
Aprender a mexer em um bit sem alterar os outros. É assim que se configuram os periféricos de um microcontrolador.

## Como funciona
Primeiro se cria uma máscara, com 1 só na posição do bit: `1 << bitn`. Depois se aplica a operação:

| Função | Instrução principal | O que faz |
|---|---|---|
| `SetBit(p, bitn)` | `orrs` | Liga o bit |
| `ResetBit(p, bitn)` | `bics` | Desliga o bit |
| `ToggleBit(p, bitn)` | `eors` | Inverte o bit |
| `ReadBit(p, bitn)` | `lsrs` e `ands` | Devolve o bit, 0 ou 1 |
| `ReadBitSlice(p, bitstart, bitend)` | `lsls` e `lsrs` | Devolve os bits de `bitstart` até `bitend` |
| `IsLittleEndian()` | `ldrb` | Devolve 1 se o byte menos significativo vem primeiro na memória |

As posições vão de 0 a 31.

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `bits.s` | As seis funções em assembly |
| `main.c` | Chama as funções e guarda os resultados |
| `stm32f030f4.ld` | Mapa de memória do STM32F030F4P6 |
| `Makefile` | Compilação |
| `st/` | Arquivos da ST e da ARM, sem alteração |

## Como compilar
Precisa do `arm-none-eabi-gcc` no PATH.

```
mingw32-make
```

No Linux, use `make`. O programa é gerado em `build/manipulacao_de_bits.elf`.

## Resultado esperado
Todas as variáveis de teste começam em `0xF0`. Este lab não usa nenhum módulo, só a placa e o ST-Link. Rode com o depurador, pare no `while (1)` e veja as variáveis:

| Variável | Operação | Valor |
|---|---|---|
| `set_value` | Liga o bit 0 | `0x000000F1` |
| `reset_value` | Desliga o bit 4 | `0x000000E0` |
| `toggle_value` | Inverte o bit 31 | `0x800000F0` |
| `bit_result` | Lê o bit 7 | 1 |
| `slice_result` | Lê os bits 2 a 5 | 12 (`1100`) |
| `little_endian` | Ordem dos bytes | 1 |
