# 11 - Banco de Registradores

Os 16 registradores do processador, descritos em SystemVerilog.

## Objetivo
Entender a diferença entre lógica combinacional, que responde na hora, e sequencial, que espera o clock.

## Como funciona
| Operação | Quantidade | Quando acontece |
|---|---|---|
| Leitura | 2 registradores ao mesmo tempo | Na hora (combinacional) |
| Escrita | 1 registrador, se `write_enable` = 1 | Na subida do clock (sequencial) |

São 2 leituras e 1 escrita porque é disso que uma instrução como `adds r0, r1, r2` precisa em um único clock.

| Registrador | Uso |
|---|---|
| `r0` a `r12` | Uso geral |
| `r13` (SP) | Topo da pilha |
| `r14` (LR) | Endereço de volta |
| `r15` (PC) | Fica fora do banco: a leitura devolve a entrada `pc` e a escrita é ignorada |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `register_file.sv` | O circuito |
| `register_file_tb.sv` | Testbench: escreve, lê e confere |
| `Makefile` | Simulação |

## Como simular
Precisa do [Icarus Verilog](https://steveicarus.github.io/iverilog/) no PATH. Não precisa de FPGA.

```
mingw32-make
```

No Linux, use `make`.

## Resultado esperado
O testbench confere o reset, a escrita, a leitura e o `r15`, e termina com:

```
Todos os 35 testes passaram
```
