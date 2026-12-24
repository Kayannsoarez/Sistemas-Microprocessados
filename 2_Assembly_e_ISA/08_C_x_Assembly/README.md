# 08 - C x Assembly

A mesma função, que soma os 64 elementos de um vetor, escrita em C e em assembly do Cortex-M0.

## Objetivo
Comparar o tamanho e o tempo das duas versões, e ver quanto a otimização do compilador muda o resultado.

## Como funciona
O SysTick conta cada ciclo do processador. O programa lê o contador antes e depois de cada função, e a diferença é o tempo gasto, incluindo a chamada.

O laço em assembly tem dois truques:

- `ldmia r0!, {r3}` lê o valor e já avança o endereço, em uma só instrução.
- Contar para baixo dispensa o `cmp`, porque o `subs` já atualiza as flags.

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `sum_c.c` | Versão em C |
| `sum_asm.s` | Versão em assembly |
| `main.c` | Mede as duas versões |
| `stm32f030f4.ld` | Mapa de memória do STM32F030F4P6 |
| `Makefile` | Compilação |
| `st/` | Arquivos da ST e da ARM, sem alteração |

## Como compilar
Precisa do `arm-none-eabi-gcc` no PATH. O nível de otimização do C é escolhido em `OPT`, e o padrão é `-Os`:

```
mingw32-make
mingw32-make OPT=-O0
mingw32-make OPT=-O2
```

No Linux, use `make`. Cada nível gera a sua pasta: `build-Os`, `build-O0` e `build-O2`.

## Resultado esperado
Este lab não usa nenhum módulo, só a placa e o ST-Link. Rode com o depurador, pare no `while (1)` e veja as variáveis. `result_c` e `result_asm` devem valer 2080, a soma de 1 a 64.

| Versão | Tamanho | Ciclos |
|---|---|---|
| C com `-O0` | 60 bytes | 1716 |
| C com `-Os` | 20 bytes | 655 |
| C com `-O2` | 26 bytes | 461 |
| **Assembly** | **18 bytes** | **459** |

Ciclos pela tabela de tempos do Cortex-M0, com o GCC 13.3. No depurador, eles aparecem em `cycles_c` e `cycles_asm`.

## Conclusão
O assembly ganha com folga do C sem otimização, mas quase empata com o `-O2`. Na prática, compensa escrever em C e deixar o assembly para os trechos que precisam mesmo dele.
