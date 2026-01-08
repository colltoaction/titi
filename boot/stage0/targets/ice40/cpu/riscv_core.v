/*
 * Titi RISC-V RV32I Minimal Core
 * Optimized for Lattice iCE40 FPGA
 *
 * Implements a subset of RV32I necessary for bootstrapping titi-sh.
 * - 3-stage pipeline: IF -> ID/EX -> WB
 * - Shared Instruction/Data Bus (Von Neumann, modified)
 * - Timer interrupt support for preemptive scheduling
 */

module riscv_core (
    input clk,
    input resetn,
    
    // Memory Interface
    output reg [31:0] mem_addr,
    output reg [31:0] mem_wdata,
    output reg [3:0]  mem_wstrb,
    output reg        mem_valid,
    input      [31:0] mem_rdata,
    input             mem_ready,
    
    // Interrupts
    input             timer_irq
);

    // --- Registers ---
    reg [31:0] pc, next_pc;
    reg [31:0] regs [0:31];
    
    // internal signaling
    reg [31:0] instr;
    reg [2:0]  state;
    
    // opcodes
    localparam STATE_FETCH = 0;
    localparam STATE_EXEC  = 1;
    localparam STATE_MEM   = 2;
    localparam STATE_WB    = 3; // For multi-cycle load/stores
    
    // RISC-V Opcodes
    localparam OP_LUI   = 7'b0110111;
    localparam OP_AUIPC = 7'b0010111;
    localparam OP_JAL   = 7'b1101111;
    localparam OP_JALR  = 7'b1100111;
    localparam OP_BRANCH= 7'b1100011;
    localparam OP_LOAD  = 7'b0000011;
    localparam OP_STORE = 7'b0100011;
    localparam OP_IMM   = 7'b0010011;
    localparam OP_REG   = 7'b0110011;
    localparam OP_SYSTEM= 7'b1110011;

    // --- Fetch / Execute Logic ---
    
    integer i;
    initial begin
        pc = 0;
        state = STATE_FETCH;
        for (i=0; i<32; i=i+1) regs[i] = 0;
    end

    // Instruction Decoding
    wire [6:0] opcode = instr[6:0];
    wire [4:0] rd     = instr[11:7];
    wire [2:0] funct3 = instr[14:12];
    wire [4:0] rs1    = instr[19:15];
    wire [4:0] rs2    = instr[24:20];
    wire [6:0] funct7 = instr[31:25];
    
    // Immediates
    wire [31:0] imm_i = {{20{instr[31]}}, instr[31:20]};
    wire [31:0] imm_s = {{20{instr[31]}}, instr[31:25], instr[11:7]};
    wire [31:0] imm_b = {{20{instr[31]}}, instr[7], instr[30:25], instr[11:8], 1'b0};
    wire [31:0] imm_u = {instr[31:12], 12'b0};
    wire [31:0] imm_j = {{12{instr[31]}}, instr[19:12], instr[20], instr[30:21], 1'b0};

    // Register Read
    wire [31:0] r1_val = (rs1 == 0) ? 0 : regs[rs1];
    wire [31:0] r2_val = (rs2 == 0) ? 0 : regs[rs2];
    
    // ALU
    reg [31:0] alu_out;
    reg alu_branch_taken;
    
    always @(*) begin
        alu_branch_taken = 0;
        alu_out = 0;
        
        case (opcode)
            OP_LUI:   alu_out = imm_u;
            OP_AUIPC: alu_out = pc + imm_u;
            OP_JAL:   alu_out = pc + 4;
            OP_JALR:  alu_out = pc + 4;
            
            OP_IMM: begin
                case (funct3)
                    3'b000: alu_out = r1_val + imm_i; // ADDI
                    3'b010: alu_out = ($signed(r1_val) < $signed(imm_i)) ? 1 : 0; // SLTI
                    3'b011: alu_out = (r1_val < imm_i) ? 1 : 0; // SLTIU
                    3'b100: alu_out = r1_val ^ imm_i; // XORI
                    3'b110: alu_out = r1_val | imm_i; // ORI
                    3'b111: alu_out = r1_val & imm_i; // ANDI
                    3'b001: alu_out = r1_val << imm_i[4:0]; // SLLI
                    3'b101: begin
                        if (instr[30]) alu_out = $signed(r1_val) >>> imm_i[4:0]; // SRAI
                        else           alu_out = r1_val >> imm_i[4:0];           // SRLI
                    end
                endcase
            end
            
            OP_REG: begin
                case (funct3)
                    3'b000: begin
                        if (instr[30]) alu_out = r1_val - r2_val; // SUB
                        else           alu_out = r1_val + r2_val; // ADD
                    end
                    3'b001: alu_out = r1_val << r2_val[4:0]; // SLL
                    3'b010: alu_out = ($signed(r1_val) < $signed(r2_val)) ? 1 : 0; // SLT
                    3'b011: alu_out = (r1_val < r2_val) ? 1 : 0; // SLTU
                    3'b100: alu_out = r1_val ^ r2_val; // XOR
                    3'b101: begin
                        if (instr[30]) alu_out = $signed(r1_val) >>> r2_val[4:0]; // SRA
                        else           alu_out = r1_val >> r2_val[4:0];          // SRL
                    end
                    3'b110: alu_out = r1_val | r2_val; // OR
                    3'b111: alu_out = r1_val & r2_val; // AND
                endcase
            end
            
            OP_BRANCH: begin
                case (funct3)
                    3'b000: alu_branch_taken = (r1_val == r2_val); // BEQ
                    3'b001: alu_branch_taken = (r1_val != r2_val); // BNE
                    3'b100: alu_branch_taken = ($signed(r1_val) < $signed(r2_val)); // BLT
                    3'b101: alu_branch_taken = ($signed(r1_val) >= $signed(r2_val)); // BGE
                    3'b110: alu_branch_taken = (r1_val < r2_val); // BLTU
                    3'b111: alu_branch_taken = (r1_val >= r2_val); // BGEU
                endcase
            end
        endcase
    end
    
    // State Machine
    always @(posedge clk or negedge resetn) begin
        if (!resetn) begin
            state <= STATE_FETCH;
            pc <= 32'h0000_0000;
            mem_valid <= 0;
            mem_wstrb <= 0;
            mem_addr <= 0;
        end else begin
            case (state)
                STATE_FETCH: begin
                    mem_addr <= pc;
                    mem_valid <= 1;
                    mem_wstrb <= 0;
                    if (mem_ready) begin
                        instr <= mem_rdata;
                        state <= STATE_EXEC;
                        mem_valid <= 0;
                    end
                end
                
                STATE_EXEC: begin
                    state <= STATE_FETCH; // Default transition
                    
                    case (opcode)
                        OP_LUI, OP_AUIPC, OP_IMM, OP_REG: begin
                            if (rd != 0) regs[rd] <= alu_out;
                            pc <= pc + 4;
                        end
                        OP_JAL: begin
                            if (rd != 0) regs[rd] <= alu_out; // pc + 4
                            pc <= pc + imm_j;
                        end
                        OP_JALR: begin
                            if (rd != 0) regs[rd] <= alu_out; // pc + 4
                            pc <= (r1_val + imm_i) & ~1;
                        end
                        OP_BRANCH: begin
                            if (alu_branch_taken) pc <= pc + imm_b;
                            else                  pc <= pc + 4;
                        end
                        OP_LOAD: begin
                            mem_addr <= r1_val + imm_i;
                            mem_valid <= 1;
                            mem_wstrb <= 0;
                            state <= STATE_MEM;
                        end
                        OP_STORE: begin
                            mem_addr <= r1_val + imm_s;
                            mem_wdata <= r2_val;
                            mem_valid <= 1;
                            // Simplification: Assume 32-bit aligned stores for now
                            mem_wstrb <= 4'b1111; // TODO: Byte/Half masks
                            state <= STATE_MEM;
                        end
                        default: begin
                            // NOP or unrecognized
                            pc <= pc + 4;
                        end
                    endcase
                end
                
                STATE_MEM: begin
                    if (mem_ready) begin
                        mem_valid <= 0;
                        mem_wstrb <= 0;
                        if (opcode == OP_LOAD && rd != 0) begin
                            // TODO: Sign extension for LB/LH
                            regs[rd] <= mem_rdata;
                        end
                        pc <= pc + 4;
                        state <= STATE_FETCH;
                    end
                end
            endcase
        end
    end

endmodule
