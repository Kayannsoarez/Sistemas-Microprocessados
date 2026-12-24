/**
  * @file   cpu.sv
  * @brief  Mini processador com um subconjunto da ARMv6-M: uma instrução por clock
  */

module cpu (
  input  logic        clk,
  input  logic        reset,
  input  logic [15:0] instruction,
  input  logic [31:0] read_data,
  output logic [31:0] pc,
  output logic [31:0] data_address,
  output logic [31:0] write_data,
  output logic        memory_write,
  output logic        unknown
);

  localparam logic [1:0] RESULT_MEMORY = 2'b01;
  localparam logic [1:0] RESULT_RETURN = 2'b10;
  localparam logic [1:0] PC_BRANCH     = 2'b01;
  localparam logic [1:0] PC_REGISTER   = 2'b10;

  logic [3:0]  read_address1, read_address2, write_address;
  logic [31:0] operand1, operand2, immediate;
  logic [31:0] alu_result, result;
  logic [31:0] pc_next, pc_read, next_instruction;
  logic [3:0]  flags, alu_flags;
  logic [1:0]  alu_operation, result_source, pc_source;
  logic        use_immediate, register_write, write_nz, write_cv;

  assign next_instruction = pc + 32'd2;
  assign pc_read          = pc + 32'd4;   // no ARM, o PC lido está 4 bytes à frente

  control_unit control (
    .instruction(instruction),
    .flags(flags),
    .read_address1(read_address1),
    .read_address2(read_address2),
    .write_address(write_address),
    .immediate(immediate),
    .use_immediate(use_immediate),
    .alu_operation(alu_operation),
    .register_write(register_write),
    .memory_write(memory_write),
    .result_source(result_source),
    .write_nz(write_nz),
    .write_cv(write_cv),
    .pc_source(pc_source),
    .unknown(unknown)
  );

  register_file registers (
    .clk(clk),
    .reset(reset),
    .write_enable(register_write),
    .read_address1(read_address1),
    .read_address2(read_address2),
    .write_address(write_address),
    .write_data(result),
    .pc(pc_read),
    .read_data1(operand1),
    .read_data2(operand2)
  );

  alu main_alu (
    .a(operand1),
    .b(use_immediate ? immediate : operand2),
    .operation(alu_operation),
    .result(alu_result),
    .flags(alu_flags)
  );

  assign data_address = alu_result;
  assign write_data   = operand2;

  // Valor que vai para o registrador de destino
  always_comb begin
    case (result_source)
      RESULT_MEMORY: result = read_data;
      RESULT_RETURN: result = {next_instruction[31:1], 1'b1};   // bit 0 = modo Thumb
      default:       result = alu_result;
    endcase
  end

  // Endereço da próxima instrução
  always_comb begin
    case (pc_source)
      PC_BRANCH:   pc_next = pc_read + immediate;
      PC_REGISTER: pc_next = {operand2[31:1], 1'b0};
      default:     pc_next = next_instruction;
    endcase
  end

  always_ff @(posedge clk) begin
    if (reset) begin
      pc    <= 32'b0;
      flags <= 4'b0;
    end
    else begin
      pc <= pc_next;
      if (write_nz)
        flags[3:2] <= alu_flags[3:2];
      if (write_cv)
        flags[1:0] <= alu_flags[1:0];
    end
  end

endmodule
