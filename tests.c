#include "cpu.h"
#include "instruction.h"
#include <assert.h>
#include <stdio.h>

int main() {
  cpudata cpu = {0};

  // ============================
  // I-TYPE INSTRUCTIONS
  // ============================
  // ADDI x1, x0, 5
  read_ins(5 << 20 | 0 << 15 | 0 << 12 | 1 << 7 | 0b0010011, &cpu);
  assert(cpu.x[1] == 5);

  // XORI x2, x1, 3
  read_ins(3 << 20 | 1 << 15 | 0x4 << 12 | 2 << 7 | 0b0010011, &cpu);
  assert(cpu.x[2] == (5 ^ 3));

  // ORI x3, x1, 2
  read_ins(2 << 20 | 1 << 15 | 0x6 << 12 | 3 << 7 | 0b0010011, &cpu);
  assert(cpu.x[3] == (5 | 2));

  // ANDI x4, x2, 7
  read_ins(7 << 20 | 2 << 15 | 0x7 << 12 | 4 << 7 | 0b0010011, &cpu);
  assert(cpu.x[4] == ((5 ^ 3) & 7));

  // SLLI x5, x1, 1
  read_ins(0x0 << 25 | 1 << 20 | 1 << 15 | 0x1 << 12 | 5 << 7 | 0b0010011,
           &cpu);
  assert(cpu.x[5] == (5 << 1));

  // SRLI x6, x1, 1
  read_ins(0x0 << 25 | 1 << 20 | 1 << 15 | 0x5 << 12 | 6 << 7 | 0b0010011,
           &cpu);
  assert(cpu.x[6] == (5 >> 1));

  // SRAI x7, x1, 1
  read_ins(0x20 << 25 | 1 << 20 | 1 << 15 | 0x5 << 12 | 7 << 7 | 0b0010011,
           &cpu);
  assert(cpu.x[7] == ((int32_t)5 >> 1));

  // SLTI x8, x1, 10
  read_ins(10 << 20 | 1 << 15 | 0x2 << 12 | 8 << 7 | 0b0010011, &cpu);
  assert(cpu.x[8] == 1);

  // SLTIU x9, x1, 10
  read_ins(10 << 20 | 1 << 15 | 0x3 << 12 | 9 << 7 | 0b0010011, &cpu);
  assert(cpu.x[9] == 1);

  // ============================
  // R-TYPE INSTRUCTIONS
  // ============================
  // ADD x10, x1, x2
  read_ins(0x0 << 25 | 2 << 20 | 1 << 15 | 0x0 << 12 | 10 << 7 | 0b0110011,
           &cpu);
  assert(cpu.x[10] == (5 + (5 ^ 3)));

  // SUB x11, x2, x1
  read_ins(0x20 << 25 | 1 << 20 | 2 << 15 | 0x0 << 12 | 11 << 7 | 0b0110011,
           &cpu);
  assert(cpu.x[11] == ((5 ^ 3) - 5));

  // XOR x12, x1, x2
  read_ins(0x0 << 25 | 2 << 20 | 1 << 15 | 0x4 << 12 | 12 << 7 | 0b0110011,
           &cpu);
  assert(cpu.x[12] == (5 ^ (5 ^ 3)));

  // OR x13, x1, x2
  read_ins(0x0 << 25 | 2 << 20 | 1 << 15 | 0x6 << 12 | 13 << 7 | 0b0110011,
           &cpu);
  assert(cpu.x[13] == (5 | (5 ^ 3)));

  // AND x14, x1, x2
  read_ins(0x0 << 25 | 2 << 20 | 1 << 15 | 0x7 << 12 | 14 << 7 | 0b0110011,
           &cpu);
  assert(cpu.x[14] == (5 & (5 ^ 3)));

  // SLL x15, x1, x2
  read_ins(0x0 << 25 | 2 << 20 | 1 << 15 | 0x1 << 12 | 15 << 7 | 0b0110011,
           &cpu);
  assert(cpu.x[15] == (5 << ((5 ^ 3) & 0x1F)));

  // SLT x16, x1, x2
  read_ins(0x0 << 25 | 2 << 20 | 1 << 15 | 0x2 << 12 | 16 << 7 | 0b0110011,
           &cpu);
  assert(cpu.x[16] == (5 < (5 ^ 3) ? 1 : 0));

  // SLTU x17, x1, x2
  read_ins(0x0 << 25 | 2 << 20 | 1 << 15 | 0x3 << 12 | 17 << 7 | 0b0110011,
           &cpu);
  assert(cpu.x[17] == (5 < (5 ^ 3) ? 1 : 0));

  // SRL x18, x1, x2
  read_ins(0x0 << 25 | 2 << 20 | 1 << 15 | 0x5 << 12 | 18 << 7 | 0b0110011,
           &cpu);
  assert(cpu.x[18] == ((uint32_t)5 >> ((5 ^ 3) & 0x1F)));

  // SRA x19, x1, x2
  read_ins(0x20 << 25 | 2 << 20 | 1 << 15 | 0x5 << 12 | 19 << 7 | 0b0110011,
           &cpu);
  assert(cpu.x[19] == ((int32_t)5 >> ((5 ^ 3) & 0x1F)));

  // ============================
  // RV32M MULTIPLY INSTRUCTIONS
  // ============================
  // MUL x20, x1, x2
  read_ins(0x01 << 25 | 2 << 20 | 1 << 15 | 0x0 << 12 | 20 << 7 | 0b0110011,
           &cpu);
  assert(cpu.x[20] == (int32_t)(5 * (5 ^ 3)));

  // MULH x21, x1, x2
  read_ins(0x01 << 25 | 2 << 20 | 1 << 15 | 0x1 << 12 | 21 << 7 | 0b0110011,
           &cpu);
  int64_t prod = (int64_t)5 * (int64_t)(5 ^ 3);
  assert(cpu.x[21] == (int32_t)(prod >> 32));

  // MULHSU x22, x1, x2
  read_ins(0x01 << 25 | 2 << 20 | 1 << 15 | 0x2 << 12 | 22 << 7 | 0b0110011,
           &cpu);
  prod = (int64_t)5 * (uint64_t)(5 ^ 3);
  assert(cpu.x[22] == (int32_t)(prod >> 32));

  // MULHU x23, x1, x2
  read_ins(0x01 << 25 | 2 << 20 | 1 << 15 | 0x3 << 12 | 23 << 7 | 0b0110011,
           &cpu);
  uint64_t uprod = (uint64_t)5 * (uint64_t)(5 ^ 3);
  assert(cpu.x[23] == (uint32_t)(uprod >> 32));

  printf("[ALL RV32I + RV32M TESTS PASSED]\n");

  // ----------------------------
  // S-TYPE STORE INSTRUCTIONS
  // ----------------------------
  cpu.x[1] = 100;  // base
  cpu.x[2] = 0xAB; // value

  // SB x2, 0(x1)
  read_ins(0 << 25 | 2 << 20 | 1 << 15 | 0 << 12 | 0 << 7 | 0x23, &cpu);
  assert(cpu.mem[100] == 0xAB);

  // SH x2, 2(x1)
  cpu.x[2] = 0xCDEF;
  read_ins(0 << 25 | 2 << 20 | 1 << 15 | 1 << 12 | 2 << 7 | 0x23, &cpu);
  assert(cpu.mem[102] == 0xEF);
  assert(cpu.mem[103] == 0xCD);

  // SW x2, 4(x1)
  cpu.x[2] = 0x12345678;
  read_ins(0 << 25 | 2 << 20 | 1 << 15 | 2 << 12 | 4 << 7 | 0x23, &cpu);
  assert(cpu.mem[104] == 0x78);
  assert(cpu.mem[105] == 0x56);
  assert(cpu.mem[106] == 0x34);
  assert(cpu.mem[107] == 0x12);

  printf("[TEST] S-TYPE PASSED\n");

  // ----------------------------
  // B-TYPE BRANCH INSTRUCTIONS
  // ----------------------------
  cpu.pc = 0;
  cpu.x[1] = 5;
  cpu.x[2] = 5;

  // BEQ x1, x2, +8
  uint32_t imm = 8;
  uint32_t imm12 = (imm >> 12) & 0x1;
  uint32_t imm11 = (imm >> 11) & 0x1;
  uint32_t imm10_5 = (imm >> 5) & 0x3F;
  uint32_t imm4_1 = (imm >> 1) & 0xF;
  uint32_t beq_instr = (imm12 << 31) | (imm10_5 << 25) | (2 << 20) | (1 << 15) |
                       (0 << 12) | (imm4_1 << 8) | (imm11 << 7) | 0b1100011;
  read_ins(beq_instr, &cpu);
  assert(cpu.pc == 8);

  printf("[TEST] B-TYPE PASSED\n");

  // ----------------------------
  // JAL INSTRUCTION
  // ----------------------------
  cpu.pc = 0;
  uint32_t jal_imm = 16;
  uint32_t jal_instr =
      ((jal_imm & 0x1000) << 19) |    // imm[20]
      ((jal_imm & 0xFF0) << 20) |     // imm[10:1]
      ((jal_imm & 0x800) << 9) |      // imm[11]
      ((jal_imm & 0x7FE00000) >> 0) | // imm[19:12] not needed for small test
      (1 << 7) | 0b1101111;           // rd=1, opcode=JAL
  read_ins(jal_instr, &cpu);
  assert(cpu.x[1] == 4); // PC+4
  assert(cpu.pc == 16);

  // ----------------------------
  // JALR INSTRUCTION
  // ----------------------------
  cpu.pc = 0;
  cpu.x[1] = 100;
  uint32_t jalr_imm = 12;
  uint32_t jalr_instr =
      (jalr_imm << 20) | (1 << 15) | (0x0 << 12) | (2 << 7) | 0b1100111;
  read_ins(jalr_instr, &cpu);
  assert(cpu.x[2] == 4); // rd = PC+4
  assert(cpu.pc == 112); // PC = rs1 + imm

  // ----------------------------
  // LUI / AUIPC
  // ----------------------------
  // LUI x3, 0x12345
  uint32_t lui_instr = (0x12345 << 12) | (3 << 7) | 0b0110111;
  read_ins(lui_instr, &cpu);
  assert(cpu.x[3] == 0x12345000);

  // AUIPC x4, 0x1
  cpu.pc = 0x100;
  uint32_t auipc_instr = (0x1 << 12) | (4 << 7) | 0b0010111;
  read_ins(auipc_instr, &cpu);
  assert(cpu.x[4] == 0x100 + 0x1000); // PC + imm<<12

  printf("[TEST] J / LUI / AUIPC / ECALL \n");
  printf("[ALL EXTRA INSTRUCTIONS PASSED]\n");
  return 0;
}
