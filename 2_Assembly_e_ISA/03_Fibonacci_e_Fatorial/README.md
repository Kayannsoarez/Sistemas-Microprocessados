# 03 - Fibonacci e Fatorial

Duas funções com laço, escritas em assembly do Cortex-M0 e chamadas pelo C.

## Objetivo
Praticar laços e o uso dos registradores `r0` a `r3`, que a função pode alterar sem salvar na pilha.

## Como funciona
| Função | Ideia | Maior n em 32 bits |
|---|---|---|
| `fibonacci(n)` | Guarda os dois últimos números e soma, n vezes | 47 |
| `fatorial(n)` | Multiplica n por n - 1, até chegar a 1 | 12 |

Acima desses valores, o resultado não cabe em 32 bits e sai errado.

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `fibonacci.s` | n-ésimo número de Fibonacci |
| `fatorial.s` | Fatorial de n |
| `main.c` | Chama as funções e guarda os resultados |
| `stm32f030f4.ld` | Mapa de memória do STM32F030F4P6 |
| `Makefile` | Compilação |
| `st/` | Arquivos da ST e da ARM, sem alteração |

## Como compilar
Precisa do `arm-none-eabi-gcc` no PATH.

```
mingw32-make
```

No Linux, use `make`. O programa é gerado em `build/fibonacci_e_fatorial.elf`.

## Resultado esperado
Este lab não usa nenhum módulo, só a placa e o ST-Link. Rode com o depurador, pare no `while (1)` e veja as variáveis:

| Variável | Conta | Valor |
|---|---|---|
| `fibonacci_result` | `fibonacci(10)` | 55 |
| `fatorial_result` | `fatorial(5)` | 120 |
