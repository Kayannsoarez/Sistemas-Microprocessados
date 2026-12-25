# 13 - Instrução CMP

O mini processador do lab 12 ganha uma instrução nova: o `cmp` com imediato.

## Objetivo
Aprender a adicionar uma instrução a um processador: achar a codificação, reconhecer os bits e gerar os sinais de controle.

## Como funciona
O manual da ARMv6-M define a codificação de `cmp rn, #imm8`:

| Bits 15 a 11 | Bits 10 a 8 | Bits 7 a 0 |
|---|---|---|
| `00101` | Registrador `rn` | Imediato |

O `cmp` é um `subs` que descarta o resultado. A ALU já sabe subtrair, então só a unidade de controle muda:

| Sinal | `subs` | `cmp` |
|---|---|---|
| Operação da ALU | Subtração | Subtração |
| Atualiza as flags | Sim | Sim |
| **Grava o registrador** | **Sim** | **Não** |

É este o trecho novo em `control_unit.sv`:

```systemverilog
16'b00101???????????: begin
  read_address1 = {1'b0, instruction[10:8]};
  immediate     = {24'b0, instruction[7:0]};
  use_immediate = 1'b1;
  alu_operation = ALU_SUB;
  write_nz      = 1'b1;
  write_cv      = 1'b1;
end
```

O programa também mudou: o contador agora sobe de 0 a 10, e o `cmp r3, #10` decide quando parar.

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `control_unit.sv` | Unidade de controle, com o `cmp` |
| `cpu.sv`, `alu.sv`, `register_file.sv` | Iguais aos do lab 12 |
| `cpu_tb.sv` | Testbench, igual ao do lab 12 |
| `fibonacci.s` | Programa que usa o `cmp` |
| `fibonacci.hex` | Programa montado, que o testbench carrega |
| `Makefile` | Simulação |

## Como simular
Precisa do [Icarus Verilog](https://steveicarus.github.io/iverilog/) no PATH. Não precisa de FPGA.

```
mingw32-make
```

No Linux, use `make`.

O Icarus 12 mostra avisos `sorry: constant selects in always_* processes`. É uma limitação dele e não muda o resultado.

Se mudar o `fibonacci.s`, monte de novo com `mingw32-make program`. Isso precisa do `arm-none-eabi-gcc`.

## Resultado esperado
```
Ciclos executados: 66
Fibonacci(10) = 55
Teste passou
```

Este mesmo programa não roda no processador do lab 12, que para no `cmp`:

```
ERRO: instrucao desconhecida 2b0a em 00000010
```
