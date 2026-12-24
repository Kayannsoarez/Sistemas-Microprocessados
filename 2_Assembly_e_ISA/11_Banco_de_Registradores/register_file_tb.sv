/**
  * @file   register_file_tb.sv
  * @brief  Testa o banco de registradores: reset, escrita, leitura e PC
  */

module register_file_tb;

  localparam logic [31:0] PC_VALUE = 32'h08000104;

  logic        clk = 1'b0;
  logic        reset, write_enable;
  logic [3:0]  read_address1, read_address2, write_address;
  logic [31:0] write_data, read_data1, read_data2;
  integer      tests  = 0;
  integer      errors = 0;

  register_file dut (
    .clk(clk),
    .reset(reset),
    .write_enable(write_enable),
    .read_address1(read_address1),
    .read_address2(read_address2),
    .write_address(write_address),
    .write_data(write_data),
    .pc(PC_VALUE),
    .read_data1(read_data1),
    .read_data2(read_data2)
  );

  always #5 clk = ~clk;

  // Valor de teste diferente para cada registrador
  function logic [31:0] pattern(input integer number);
    return 32'hA5A50000 + number;
  endfunction

  // Tenta escrever em um registrador e espera a subida do clock
  task write(input logic [3:0] address, input logic [31:0] value, input logic enable);
    @(negedge clk);
    write_address = address;
    write_data    = value;
    write_enable  = enable;
    @(negedge clk);
    write_enable  = 1'b0;
  endtask

  // Lê o mesmo registrador pelas duas portas e confere
  task check(input logic [3:0] address, input logic [31:0] expected);
    read_address1 = address;
    read_address2 = address;
    #1;
    tests = tests + 1;
    if (read_data1 !== expected || read_data2 !== expected) begin
      errors = errors + 1;
      $display("ERRO em r%0d: lido %h e %h, esperado %h",
               address, read_data1, read_data2, expected);
    end
  endtask

  initial begin
    write_enable  = 1'b0;
    write_address = 4'd0;
    write_data    = 32'd0;
    reset         = 1'b1;
    @(negedge clk);
    @(negedge clk);
    reset = 1'b0;

    $display("Reset: todos os registradores comecam em zero");
    for (int i = 0; i < 15; i++)
      check(i[3:0], 32'd0);

    $display("Escrita: cada registrador guarda o seu valor");
    for (int i = 0; i < 15; i++)
      write(i[3:0], pattern(i), 1'b1);
    for (int i = 0; i < 15; i++)
      check(i[3:0], pattern(i));

    $display("Escrita desligada: o valor nao muda");
    write(4'd3, 32'hFFFFFFFF, 1'b0);
    check(4'd3, pattern(3));

    $display("Escrita so na subida do clock");
    @(negedge clk);
    write_address = 4'd5;
    write_data    = 32'h12345678;
    write_enable  = 1'b1;
    check(4'd5, pattern(5));
    @(negedge clk);
    write_enable  = 1'b0;
    check(4'd5, 32'h12345678);

    $display("Leitura de dois registradores ao mesmo tempo");
    read_address1 = 4'd1;
    read_address2 = 4'd2;
    #1;
    tests = tests + 1;
    if (read_data1 !== pattern(1) || read_data2 !== pattern(2)) begin
      errors = errors + 1;
      $display("ERRO: lido %h e %h", read_data1, read_data2);
    end

    $display("r15: devolve o PC e ignora a escrita");
    write(4'd15, 32'hFFFFFFFF, 1'b1);
    check(4'd15, PC_VALUE);

    if (errors == 0)
      $display("Todos os %0d testes passaram", tests);
    else
      $display("%0d de %0d testes falharam", errors, tests);
    $finish;
  end

endmodule
