# 02 - Decisões e Laços

Um `if`, um `while` e a leitura das flags, escritos em assembly do Cortex-M0.

## Objetivo
Entender que o processador não tem `if` nem `while`: ele compara, guarda o resultado nas flags e desvia conforme elas.

## Como funciona
A instrução `cmp r0, r1` calcula `r0 - r1`, descarta o resultado e atualiza quatro flags:

| Flag | Vale 1 quando |
|---|---|
| N | O resultado é negativo |
| Z | O resultado é zero, ou seja, os números são iguais |
| C | Não houve empréstimo: `r0 >= r1`, sem sinal |
| V | O resultado não cabe em 32 bits com sinal |

O desvio que vem depois olha as flags:

| Instrução | Desvia se | Flags |
|---|---|---|
| `beq` | Iguais | Z = 1 |
| `bge` | Maior ou igual, com sinal | N = V |

## Funções
| Função | O que faz |
|---|---|
| `max(a, b)` | Devolve o maior dos dois (`if`) |
| `sum_to(n)` | Soma de 1 até n (`while`) |
| `compare_flags(a, b)` | Compara e devolve as flags, na ordem N Z C V |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `decisions.s` | As três funções em assembly |
| `main.c` | Chama as funções e guarda os resultados |
| `stm32f030f4.ld` | Mapa de memória do STM32F030F4P6 |
| `Makefile` | Compilação |
| `st/` | Arquivos da ST e da ARM, sem alteração |

## Como compilar
Precisa do `arm-none-eabi-gcc` no PATH.

```
mingw32-make
```

No Linux, use `make`. O programa é gerado em `build/decisoes_e_lacos.elf`.

## Resultado esperado
Este lab não usa nenhum módulo, só a placa e o ST-Link. Rode com o depurador, pare no `while (1)` e veja as variáveis:

| Variável | Conta | Valor |
|---|---|---|
| `max_result` | `max(-7, 4)` | 4 |
| `sum_result` | `sum_to(10)` | 55 |
| `flags_equal` | 5 e 5 | 6 (`0110`: Z e C) |
| `flags_less` | 3 e 5 | 8 (`1000`: N) |
| `flags_overflow` | -2147483648 e 1 | 3 (`0011`: C e V) |
