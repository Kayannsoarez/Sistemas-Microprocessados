# 10 - ALU

A parte do processador que faz as contas, descrita em SystemVerilog.

## Objetivo
Entender como o hardware soma, subtrai e gera as flags que os desvios do lab 02 usam.

## Como funciona
A ALU recebe dois números de 32 bits e o código da operação:

| `operation` | Operação | Flags C e V |
|---|---|---|
| `00` | Soma | Calculadas |
| `01` | Subtração | Calculadas |
| `10` | AND | Zero |
| `11` | OR | Zero |

- **Um só somador:** a subtração é feita como `a + ~b + 1`.
- **Flag C na subtração:** no ARM, C = 1 significa que não houve empréstimo.
- **Flag V:** vale 1 quando os dois operandos do somador têm o mesmo sinal e o resultado tem o sinal contrário.

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `alu.sv` | O circuito |
| `alu_tb.sv` | Testbench: aplica as entradas e confere as saídas |
| `Makefile` | Simulação |

## Como simular
Precisa do [Icarus Verilog](https://steveicarus.github.io/iverilog/) no PATH. Não precisa de FPGA.

```
mingw32-make
```

No Linux, use `make`.

O Icarus 12 mostra avisos `sorry: constant selects in always_* processes`. É uma limitação dele e não muda o resultado.

## Resultado esperado
O testbench mostra uma linha para cada caso e termina com:

```
Todos os 16 testes passaram
```
