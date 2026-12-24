/**
  * @file   alu.sv
  * @brief  Unidade lógica e aritmética de 32 bits, com as flags do Cortex-M0
  */

module alu (
  input  logic [31:0] a,
  input  logic [31:0] b,
  input  logic [1:0]  operation,  // 00: soma, 01: subtração, 10: AND, 11: OR
  output logic [31:0] result,
  output logic [3:0]  flags       // {N, Z, C, V}
);

  localparam logic [1:0] ADD = 2'b00;
  localparam logic [1:0] SUB = 2'b01;
  localparam logic [1:0] AND = 2'b10;

  logic        subtract;
  logic        arithmetic;
  logic [31:0] operand;
  logic [32:0] sum;
  logic        negative, zero, carry, overflow;

  // a - b é feito como a + ~b + 1, para usar o mesmo somador
  assign subtract   = (operation == SUB);
  assign arithmetic = (operation == ADD) || subtract;
  assign operand    = subtract ? ~b : b;
  assign sum        = {1'b0, a} + {1'b0, operand} + {32'b0, subtract};

  always_comb begin
    if (arithmetic)
      result = sum[31:0];
    else if (operation == AND)
      result = a & b;
    else
      result = a | b;
  end

  // C é o "vai um". Na subtração, C = 1 significa que não houve empréstimo.
  // V indica que o resultado não cabe em 32 bits com sinal.
  assign negative = result[31];
  assign zero     = (result == 32'b0);
  assign carry    = arithmetic & sum[32];
  assign overflow = arithmetic & (a[31] == operand[31]) & (a[31] != sum[31]);

  assign flags = {negative, zero, carry, overflow};

endmodule
