# 01 - Primeira Função

O programa em C chama uma função escrita em assembly do Cortex-M0, que soma dois números.

## Objetivo
Entender como o C e o assembly conversam: por onde os valores entram e por onde o resultado sai.

## Como funciona
O padrão da ARM (AAPCS) define o papel de cada registrador em uma chamada de função:

| Registrador | Papel em `add(2, 3)` |
|---|---|
| `r0` | Entra com o 1º número (2) e sai com o resultado (5) |
| `r1` | Entra com o 2º número (3) |
| `lr` | Guarda o endereço de volta para a `main` |

A função tem só duas instruções, de 16 bits cada:

| Instrução | Em binário | O que faz |
|---|---|---|
| `adds r0, r0, r1` | `0x1840` | Soma `r0` e `r1` e guarda em `r0` |
| `bx lr` | `0x4770` | Volta para quem chamou |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `add.s` | Função de soma em assembly |
| `main.c` | Chama a função e guarda o resultado |
| `stm32f030f4.ld` | Mapa de memória do STM32F030F4P6 |
| `Makefile` | Compilação |
| `st/` | Arquivos da ST e da ARM, sem alteração |

## Como compilar
Precisa do `arm-none-eabi-gcc` no PATH.

```
mingw32-make
```

No Linux, use `make`. O programa é gerado em `build/primeira_funcao.elf`.

Para ver as instruções geradas:

```
arm-none-eabi-objdump -d build/primeira_funcao.elf
```

## Resultado esperado
Este lab não usa nenhum módulo, só a placa e o ST-Link. Rode com o depurador, pare no `while (1)` e veja a variável `result`:

```
result = 5
```

Para acompanhar a soma, entre na função `add` passo a passo e veja o `r0` mudar de 2 para 5.
