/**
  * @file   alu_tb.sv
  * @brief  Testa a ALU: aplica as entradas e compara com o valor esperado
  */

module alu_tb;

  localparam logic [1:0] ADD = 2'b00;
  localparam logic [1:0] SUB = 2'b01;
  localparam logic [1:0] AND = 2'b10;
  localparam logic [1:0] OR  = 2'b11;

  logic [31:0] a, b, result;
  logic [1:0]  operation;
  logic [3:0]  flags;
  integer      tests  = 0;
  integer      errors = 0;

  alu dut (
    .a(a),
    .b(b),
    .operation(operation),
    .result(result),
    .flags(flags)
  );

  // Aplica uma operação e confere o resultado e as flags {N, Z, C, V}
  task check(
    input logic [1:0]  test_operation,
    input logic [31:0] test_a,
    input logic [31:0] test_b,
    input logic [31:0] expected_result,
    input logic [3:0]  expected_flags
  );
    operation = test_operation;
    a = test_a;
    b = test_b;
    #1;
    tests = tests + 1;
    $display("  %b      %h  %h  %h  %b", operation, a, b, result, flags);
    if (result !== expected_result || flags !== expected_flags) begin
      errors = errors + 1;
      $display("  ERRO: esperado %h e %b", expected_result, expected_flags);
    end
  endtask

  initial begin
    $display("operacao  a         b         resultado NZCV");

    // Soma
    check(ADD, 32'd0,        32'd0,        32'd0,        4'b0100);
    check(ADD, 32'd2,        32'd3,        32'd5,        4'b0000);
    check(ADD, 32'hFFFFFFFF, 32'd1,        32'd0,        4'b0110);
    check(ADD, 32'h7FFFFFFF, 32'd1,        32'h80000000, 4'b1001);
    check(ADD, 32'h80000000, 32'h80000000, 32'd0,        4'b0111);
    check(ADD, 32'hFFFFFFFE, 32'hFFFFFFFF, 32'hFFFFFFFD, 4'b1010);

    // Subtração
    check(SUB, 32'd5,        32'd5,        32'd0,        4'b0110);
    check(SUB, 32'd5,        32'd3,        32'd2,        4'b0010);
    check(SUB, 32'd3,        32'd5,        32'hFFFFFFFE, 4'b1000);
    check(SUB, 32'h80000000, 32'd1,        32'h7FFFFFFF, 4'b0011);
    check(SUB, 32'h7FFFFFFF, 32'hFFFFFFFF, 32'h80000000, 4'b1001);

    // AND e OR
    check(AND, 32'hF0F0F0F0, 32'hFF00FF00, 32'hF000F000, 4'b1000);
    check(AND, 32'h0F0F0F0F, 32'hF0F0F0F0, 32'd0,        4'b0100);
    check(OR,  32'h0F0F0F0F, 32'hF0F0F0F0, 32'hFFFFFFFF, 4'b1000);
    check(OR,  32'd0,        32'd0,        32'd0,        4'b0100);
    check(OR,  32'd8,        32'd1,        32'd9,        4'b0000);

    if (errors == 0)
      $display("Todos os %0d testes passaram", tests);
    else
      $display("%0d de %0d testes falharam", errors, tests);
    $finish;
  end

endmodule
