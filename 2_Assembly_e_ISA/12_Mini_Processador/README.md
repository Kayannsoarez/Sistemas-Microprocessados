# 12 - Mini Processador

Um processador simples em SystemVerilog, que executa instruções reais do Cortex-M0 e calcula o Fibonacci.

## Objetivo
Juntar a ALU (lab 10) e o banco de registradores (lab 11) e ver um programa em assembly rodar em um processador próprio.

## Como funciona
Cada instrução é executada em um único clock:

1. **Busca:** o PC indica qual instrução ler da memória.
2. **Decodificação:** a unidade de controle descobre qual é a instrução e gera os sinais, como o decodificador do lab 09.
3. **Execução:** a ALU faz a conta com os registradores ou com o imediato.
4. **Escrita:** o resultado vai para um registrador ou para a memória, e o PC avança ou desvia.

## Instruções que ele conhece
| Tipo | Instruções |
|---|---|
| Contas | `adds` e `subs` (registrador, imediato de 3 e de 8 bits) |
| Lógica | `ands`, `orrs` |
| Memória | `ldr` e `str` (com imediato) |
| Desvios | `b`, `beq`, `bne` e as outras condições, `bx`, `blx` |

A codificação é a mesma do Cortex-M0, então o programa é montado com o `arm-none-eabi-gcc`. O que não é igual é o tempo: aqui toda instrução gasta 1 clock.

Como não há `movs`, o programa zera um registrador subtraindo ele de si mesmo: `subs r0, r0, r0`.

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `cpu.sv` | Processador: PC, flags e ligação entre as partes |
| `control_unit.sv` | Unidade de controle |
| `alu.sv` | ALU do lab 10 |
| `register_file.sv` | Banco de registradores do lab 11 |
| `cpu_tb.sv` | Testbench, com as memórias de programa e de dados |
| `fibonacci.s` | Programa em assembly |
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
Ciclos executados: 57
Fibonacci(10) = 55
Teste passou
```
