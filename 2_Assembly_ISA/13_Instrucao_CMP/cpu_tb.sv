/**
  * @file   cpu_tb.sv
  * @brief  Executa o Fibonacci no mini processador e confere o resultado
  */

module cpu_tb;

  localparam integer      PROGRAM_SIZE = 64;      // instruções de 16 bits
  localparam integer      DATA_SIZE    = 16;      // palavras de 32 bits
  localparam integer      MAX_CYCLES   = 1000;
  localparam logic [31:0] EXPECTED     = 32'd55;  // 10º número de Fibonacci

  logic        clk = 1'b0;
  logic        reset;
  logic [15:0] program_memory [0:PROGRAM_SIZE-1];
  logic [31:0] data_memory [0:DATA_SIZE-1];
  logic [15:0] instruction;
  logic [31:0] pc, last_pc, data_address, read_data, write_data;
  logic        memory_write, unknown;
  integer      cycles   = 0;
  logic        finished = 1'b0;

  cpu dut (
    .clk(clk),
    .reset(reset),
    .instruction(instruction),
    .read_data(read_data),
    .pc(pc),
    .data_address(data_address),
    .write_data(write_data),
    .memory_write(memory_write),
    .unknown(unknown)
  );

  always #5 clk = ~clk;

  assign instruction = program_memory[pc[6:1]];
  assign read_data   = data_memory[data_address[5:2]];

  always_ff @(posedge clk) begin
    if (!reset && memory_write)
      data_memory[data_address[5:2]] <= write_data;
  end

  initial begin
    $readmemh("fibonacci.hex", program_memory);
    for (int i = 0; i < DATA_SIZE; i++)
      data_memory[i] = 32'b0;

    reset = 1'b1;
    @(negedge clk);
    @(negedge clk);
    reset = 1'b0;

    // O programa termina em um desvio para ele mesmo: o PC para de mudar
    while (!finished && cycles < MAX_CYCLES) begin
      #1;
      last_pc = pc;
      if (unknown !== 1'b0) begin
        $display("ERRO: instrucao desconhecida %h em %h", instruction, pc);
        $finish;
        finished = 1'b1;
      end
      else begin
        @(negedge clk);
        cycles   = cycles + 1;
        finished = (pc === last_pc);
      end
    end

    if (unknown === 1'b0) begin
      $display("Ciclos executados: %0d", cycles);
      $display("Fibonacci(10) = %0d", data_memory[0]);
      if (finished && data_memory[0] === EXPECTED)
        $display("Teste passou");
      else
        $display("ERRO: esperado %0d", EXPECTED);
      $finish;
    end
  end

endmodule
