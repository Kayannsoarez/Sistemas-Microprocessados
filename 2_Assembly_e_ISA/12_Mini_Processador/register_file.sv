/**
  * @file   register_file.sv
  * @brief  Banco com os 16 registradores do Cortex-M0: 2 leituras e 1 escrita
  */

module register_file (
  input  logic        clk,
  input  logic        reset,
  input  logic        write_enable,
  input  logic [3:0]  read_address1,
  input  logic [3:0]  read_address2,
  input  logic [3:0]  write_address,
  input  logic [31:0] write_data,
  input  logic [31:0] pc,             // valor lido em r15
  output logic [31:0] read_data1,
  output logic [31:0] read_data2
);

  localparam logic [3:0] PC_ADDRESS = 4'd15;

  // r0 a r12, r13 (SP) e r14 (LR). O r15 (PC) fica fora do banco
  logic [31:0] registers [0:14];

  // A escrita acontece só na subida do clock
  always_ff @(posedge clk) begin
    if (reset) begin
      for (int i = 0; i < 15; i++)
        registers[i] <= 32'b0;
    end
    else if (write_enable && write_address != PC_ADDRESS)
      registers[write_address] <= write_data;
  end

  // A leitura não espera o clock
  assign read_data1 = (read_address1 == PC_ADDRESS) ? pc : registers[read_address1];
  assign read_data2 = (read_address2 == PC_ADDRESS) ? pc : registers[read_address2];

endmodule
