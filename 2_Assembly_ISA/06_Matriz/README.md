# 06 - Matriz

Uma função em assembly do Cortex-M0 que preenche uma matriz e recebe 5 parâmetros.

## Objetivo
Entender como passar mais de 4 parâmetros para uma função e como uma matriz fica guardada na memória.

## Como funciona
Só os 4 primeiros parâmetros vão em registradores. O 5º, que é o endereço da matriz, vai na pilha:

| Parâmetro | Onde chega | Significado |
|---|---|---|
| `lines` | `r0` | Número de linhas |
| `columns` | `r1` | Número de colunas |
| `a` | `r2` | Quanto o valor cresce a cada linha |
| `b` | `r3` | Quanto o valor cresce a cada coluna |
| `p` | Pilha | Endereço da matriz |

A função começa salvando 5 registradores, que ocupam 20 bytes. Por isso o 5º parâmetro é lido em `[sp, #20]`.

Cada elemento recebe `p[i][j] = a * i + b * j`. As linhas ficam uma depois da outra na memória, então basta gravar e avançar. A função usa só somas, sem multiplicar.

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `matriz.s` | Preenchimento da matriz em assembly |
| `main.c` | Matriz de teste e chamada da função |
| `stm32f030f4.ld` | Mapa de memória do STM32F030F4P6 |
| `Makefile` | Compilação |
| `st/` | Arquivos da ST e da ARM, sem alteração |

## Como compilar
Precisa do `arm-none-eabi-gcc` no PATH.

```
mingw32-make
```

No Linux, use `make`. O programa é gerado em `build/matriz.elf`.

## Resultado esperado
Este lab não usa nenhum módulo, só a placa e o ST-Link. Rode com o depurador, pare no `while (1)` e veja a variável `result`:

| | Coluna 0 | Coluna 1 | Coluna 2 | Coluna 3 |
|---|---|---|---|---|
| **Linha 0** | 0 | 1 | 2 | 3 |
| **Linha 1** | 10 | 11 | 12 | 13 |
| **Linha 2** | 20 | 21 | 22 | 23 |
