# 09 - Decodificador de Instruções

Um programa em C, para o PC, que transforma código de máquina do Cortex-M0 em assembly.

## Objetivo
Entender como cada instrução é guardada em binário. É a ligação entre o assembly (labs 01 a 08) e o mini processador (labs 10 a 13), que faz essa mesma decodificação em hardware.

## Como funciona
Os 16 bits de uma instrução são divididos em campos. Por exemplo, o `0x1840`:

| Bits 15 a 9 | Bits 8 a 6 | Bits 5 a 3 | Bits 2 a 0 |
|---|---|---|---|
| `0001100` | `001` | `000` | `000` |
| `adds` com registradores | `r1` | `r0` | `r0` (destino) |

O resultado é `adds r0, r0, r1`.

No código, cada instrução é uma linha de uma tabela, com o padrão dos bits e o texto:

```c
{"0001100mmmnnnddd", "adds %d, %n, %m"},
```

O programa procura a primeira linha em que os bits fixos (0 e 1) combinam e preenche o texto com os campos (letras).

## O que ele reconhece
- Todas as instruções de 16 bits da ARMv6-M, que é a arquitetura do Cortex-M0.
- O `bl`, que ocupa 32 bits. As outras de 32 bits (`mrs`, `msr`, `dmb`, `dsb` e `isb`) aparecem como desconhecidas.

Nos desvios, o ponto é o endereço da própria instrução: `bne .-6` volta 6 bytes.

## Como compilar e usar
Precisa do `gcc` no PATH.

```
mingw32-make
build\decoder 0x1840 0x4770
```

No Linux, use `make` e `./build/decoder`.

## Resultado esperado
```
> build\decoder 0x1840 0x4770 0xB510 0xF000 0xF805 0xD1FB
0x1840       adds r0, r0, r1
0x4770       bx lr
0xB510       push {r4, lr}
0xF000 0xF805  bl .+14
0xD1FB       bne .-6
```

Para testar com outros códigos, pegue os de qualquer lab com `arm-none-eabi-objdump -d`.
