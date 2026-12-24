/**
  * @file   control_unit.sv
  * @brief  Decodifica a instrução e gera os sinais de controle do processador
  */

module control_unit (
  input  logic [15:0] instruction,
  input  logic [3:0]  flags,            // {N, Z, C, V}
  output logic [3:0]  read_address1,
  output logic [3:0]  read_address2,
  output logic [3:0]  write_address,
  output logic [31:0] immediate,
  output logic        use_immediate,    // 1: o 2º operando da ALU é o imediato
  output logic [1:0]  alu_operation,
  output logic        register_write,
  output logic        memory_write,
  output logic [1:0]  result_source,    // o que vai para o registrador
  output logic        write_nz,         // atualiza as flags N e Z
  output logic        write_cv,         // atualiza as flags C e V
  output logic [1:0]  pc_source,        // de onde vem o próximo PC
  output logic        unknown           // instrução que o processador não conhece
);

  localparam logic [1:0] ALU_ADD = 2'b00;
  localparam logic [1:0] ALU_SUB = 2'b01;
  localparam logic [1:0] ALU_AND = 2'b10;
  localparam logic [1:0] ALU_OR  = 2'b11;

  localparam logic [1:0] RESULT_ALU    = 2'b00;
  localparam logic [1:0] RESULT_MEMORY = 2'b01;
  localparam logic [1:0] RESULT_RETURN = 2'b10;

  localparam logic [1:0] PC_NEXT     = 2'b00;
  localparam logic [1:0] PC_BRANCH   = 2'b01;
  localparam logic [1:0] PC_REGISTER = 2'b10;

  localparam logic [3:0] LINK_REGISTER = 4'd14;

  logic negative, zero, carry, overflow;
  logic condition;
  logic condition_valid;

  assign {negative, zero, carry, overflow} = flags;

  // Condição dos desvios condicionais (bits 11 a 8 da instrução)
  always_comb begin
    condition_valid = 1'b1;
    case (instruction[11:8])
      4'b0000: condition = zero;                              // eq
      4'b0001: condition = !zero;                             // ne
      4'b0010: condition = carry;                             // cs
      4'b0011: condition = !carry;                            // cc
      4'b0100: condition = negative;                          // mi
      4'b0101: condition = !negative;                         // pl
      4'b0110: condition = overflow;                          // vs
      4'b0111: condition = !overflow;                         // vc
      4'b1000: condition = carry && !zero;                    // hi
      4'b1001: condition = !carry || zero;                    // ls
      4'b1010: condition = (negative == overflow);            // ge
      4'b1011: condition = (negative != overflow);            // lt
      4'b1100: condition = !zero && (negative == overflow);   // gt
      4'b1101: condition = zero || (negative != overflow);    // le
      default: begin
        condition       = 1'b0;
        condition_valid = 1'b0;
      end
    endcase
  end

  always_comb begin
    // Valores padrão: não altera nada e segue para a próxima instrução
    read_address1  = {1'b0, instruction[5:3]};
    read_address2  = {1'b0, instruction[8:6]};
    write_address  = {1'b0, instruction[2:0]};
    immediate      = 32'b0;
    use_immediate  = 1'b0;
    alu_operation  = ALU_ADD;
    register_write = 1'b0;
    memory_write   = 1'b0;
    result_source  = RESULT_ALU;
    write_nz       = 1'b0;
    write_cv       = 1'b0;
    pc_source      = PC_NEXT;
    unknown        = 1'b0;

    casez (instruction)
      // adds e subs, com registrador ou imediato de 3 bits
      16'b00011???????????: begin
        immediate      = {29'b0, instruction[8:6]};
        use_immediate  = instruction[10];
        alu_operation  = instruction[9] ? ALU_SUB : ALU_ADD;
        register_write = 1'b1;
        write_nz       = 1'b1;
        write_cv       = 1'b1;
      end

      // adds e subs, com imediato de 8 bits
      16'b0011????????????: begin
        read_address1  = {1'b0, instruction[10:8]};
        write_address  = {1'b0, instruction[10:8]};
        immediate      = {24'b0, instruction[7:0]};
        use_immediate  = 1'b1;
        alu_operation  = instruction[11] ? ALU_SUB : ALU_ADD;
        register_write = 1'b1;
        write_nz       = 1'b1;
        write_cv       = 1'b1;
      end

      // cmp com imediato de 8 bits: um subs que não guarda o resultado
      16'b00101???????????: begin
        read_address1 = {1'b0, instruction[10:8]};
        immediate     = {24'b0, instruction[7:0]};
        use_immediate = 1'b1;
        alu_operation = ALU_SUB;
        write_nz      = 1'b1;
        write_cv      = 1'b1;
      end

      // ands
      16'b0100000000??????: begin
        read_address1  = {1'b0, instruction[2:0]};
        read_address2  = {1'b0, instruction[5:3]};
        alu_operation  = ALU_AND;
        register_write = 1'b1;
        write_nz       = 1'b1;
      end

      // orrs
      16'b0100001100??????: begin
        read_address1  = {1'b0, instruction[2:0]};
        read_address2  = {1'b0, instruction[5:3]};
        alu_operation  = ALU_OR;
        register_write = 1'b1;
        write_nz       = 1'b1;
      end

      // bx e blx. O blx também guarda o endereço de volta no lr
      16'b01000111?????000: begin
        read_address2  = instruction[6:3];
        write_address  = LINK_REGISTER;
        register_write = instruction[7];
        result_source  = RESULT_RETURN;
        pc_source      = PC_REGISTER;
      end

      // str e ldr, com imediato de 5 bits contado em palavras
      16'b0110????????????: begin
        read_address2  = {1'b0, instruction[2:0]};
        immediate      = {25'b0, instruction[10:6], 2'b00};
        use_immediate  = 1'b1;
        memory_write   = !instruction[11];
        register_write = instruction[11];
        result_source  = RESULT_MEMORY;
      end

      // Desvio condicional
      16'b1101????????????: begin
        immediate = {{23{instruction[7]}}, instruction[7:0], 1'b0};
        pc_source = condition ? PC_BRANCH : PC_NEXT;
        unknown   = !condition_valid;
      end

      // Desvio sem condição
      16'b11100???????????: begin
        immediate = {{20{instruction[10]}}, instruction[10:0], 1'b0};
        pc_source = PC_BRANCH;
      end

      default: unknown = 1'b1;
    endcase
  end

endmodule
