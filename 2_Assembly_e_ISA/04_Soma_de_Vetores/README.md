# 04 - Soma de Vetores

Uma função em assembly do Cortex-M0 que soma dois vetores e guarda o resultado no primeiro.

## Objetivo
Entender como o assembly acessa a memória por ponteiros e por que alguns registradores precisam ser salvos na pilha.

## Como funciona
O Cortex-M0 não faz contas direto na memória. Para cada elemento, a função:

1. Lê os dois valores com `ldr`.
2. Soma com `adds`.
3. Grava com `str`.
4. Avança os dois endereços em 4, porque cada `int` ocupa 4 bytes.

A função usa o `r4`. Pelo padrão da ARM (AAPCS), quem altera `r4` a `r11` precisa devolver o valor original. Por isso ela começa com `push {r4, lr}` e termina com `pop {r4, pc}`.

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `soma.s` | Soma dos vetores em assembly |
| `main.c` | Vetores de teste e chamada da função |
| `stm32f030f4.ld` | Mapa de memória do STM32F030F4P6 |
| `Makefile` | Compilação |
| `st/` | Arquivos da ST e da ARM, sem alteração |

## Como compilar
Precisa do `arm-none-eabi-gcc` no PATH.

```
mingw32-make
```

No Linux, use `make`. O programa é gerado em `build/soma_de_vetores.elf`.

## Resultado esperado
Este lab não usa nenhum módulo, só a placa e o ST-Link. Rode com o depurador, pare no `while (1)` e veja as variáveis:

| Vetor | Antes | Depois |
|---|---|---|
| `first` | 1, 2, 3, 4, 5 | 11, 22, 33, 44, -45 |
| `second` | 10, 20, 30, 40, -50 | Não muda |
