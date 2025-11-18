// THESE ARE THE BASE INSTRUCTIONS FOR THE RISC-V INSTRUCTIONS SET
// RV32I ONLY FOR INTEGERS

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "cpu.h"
#include "memory.h"

// This function needs some sort of understaing of the change the PC causes
static void ins_B(const uint32_t instruction, cpudata *cpu) {
  uint8_t funct3 = (instruction >> 12) & 0x7;
  uint8_t rs1 = (instruction >> 15) & 0x1F;
  uint8_t rs2 = (instruction >> 20) & 0x1F;

  // Reading the imm
  // As its's divided into parts and saved separately
  uint8_t imm12 = (instruction >> 31) & 0x1;
  uint8_t imm10_5 = (instruction >> 25) & 0x3F;
  uint8_t imm11 = (instruction >> 7) & 0x1;
  uint8_t imm4_1 = (instruction >> 8) & 0xF;

  int32_t imm = (imm12 << 12) | (imm11 << 11) | (imm10_5 << 5) | (imm4_1 << 1);

  // BASIC INTEGER INSTRUCTIONS IMPLEMENTED
  switch (funct3) {
  case 0x0:
    if (cpu->x[rs1] == cpu->x[rs2]) {
      cpu->pc += imm;
      return;
    }
    break;
  case 0x1:
    if (cpu->x[rs1] != cpu->x[rs2]) {
      cpu->pc += imm;
      return;
    }
    break;
  case 0x4:
    if ((int32_t)cpu->x[rs1] < (int32_t)cpu->x[rs2]) {
      cpu->pc += imm;
      return;
    }
    break;
  case 0x5:
    if ((int32_t)cpu->x[rs1] >= (int32_t)cpu->x[rs2]) {
      cpu->pc += imm;
      return;
    }
    break;
  case 0x6:
    if (cpu->x[rs1] < cpu->x[rs2]) {
      cpu->pc += imm;
      return;
    }
    break;
  case 0x7:
    if (cpu->x[rs1] >= cpu->x[rs2]) {
      cpu->pc += imm;
      return;
    }
    break;
  }
  cpu->pc += 4;
}

// THIS HAS:
// EXPANDED MULTI
// BASE INTEGER
static void ins_R(const uint32_t instruction, cpudata *cpu) {
  uint8_t rd = (instruction >> 7) & 0x1F;
  uint8_t funct3 = (instruction >> 12) & 0x7;
  uint8_t rs1 = (instruction >> 15) & 0x1F;
  uint8_t rs2 = (instruction >> 20) & 0x1F;
  uint8_t funct7 = (instruction >> 25) & 0x7F;

  if (rd == 0)
    return;

  switch (funct7) {

    // THE BASIC INTERGER INSTRUCTIONS
  case 0x0:
  case 0x20:
    switch (funct3) {
    case 0x0:
      if (funct7 == 0x20)
        cpu->x[rd] = cpu->x[rs1] - cpu->x[rs2];
      else if (funct7 == 0x0)
        cpu->x[rd] = cpu->x[rs1] + cpu->x[rs2];
      break;
    case 0x4:
      cpu->x[rd] = cpu->x[rs1] ^ cpu->x[rs2];
      break;
    case 0x6:
      cpu->x[rd] = cpu->x[rs1] | cpu->x[rs2];
      break;
    case 0x7:
      cpu->x[rd] = cpu->x[rs1] & cpu->x[rs2];
      break;
    case 0x1:
      cpu->x[rd] = cpu->x[rs1] << cpu->x[rs2];
      break;
    case 0x5:
      if (funct7 == 0x20)
        cpu->x[rd] = (int32_t)cpu->x[rs1] >> cpu->x[rs2];
      else if (funct7 == 0x0)
        cpu->x[rd] = (uint32_t)cpu->x[rs1] >> cpu->x[rs2];
      break;
    case 0x2:
      cpu->x[rd] = ((int32_t)cpu->x[rs1] < (int32_t)cpu->x[rs2]) ? 1 : 0;
      break;
    case 0x3:
      cpu->x[rd] = (cpu->x[rs1] < cpu->x[rs2]) ? 1 : 0;
      break;
    }
    break;
    // MULTIPLY EXTENTION
  case 0x01:
    switch (funct3) {
    case 0x0: // LOWER 32 BITS
      cpu->x[rd] = cpu->x[rs1] * cpu->x[rs2];
      break;
    case 0x1: { // UPPER 32 BITS
      int64_t prod = (int64_t)cpu->x[rs1] * (int64_t)cpu->x[rs2];
      cpu->x[rd] = (int32_t)(prod >> 32);
      break;
    }
    case 0x2: {
      int64_t prod = (int64_t)cpu->x[rs1] * (uint64_t)cpu->x[rs2];
      cpu->x[rd] = (int32_t)(prod >> 32);
      break;
    }
    case 0x3: {
      uint64_t prod = (uint64_t)cpu->x[rs1] * (uint64_t)cpu->x[rs2];
      cpu->x[rd] = (uint32_t)(prod >> 32);
      break;
    }
    case 0x4:
      cpu->x[rd] = (int32_t)cpu->x[rs1] / (int32_t)cpu->x[rs2];
      break;
    case 0x5:
      cpu->x[rd] = cpu->x[rs1] / cpu->x[rs2];
      break;
    case 0x6:
      cpu->x[rd] = (int32_t)cpu->x[rs1] % (int32_t)cpu->x[rs2];
      break;
    case 0x7:
      cpu->x[rd] = cpu->x[rs1] % cpu->x[rs2];
      break;
    }
  }
  cpu->pc += 4;
}

static uint32_t (*ins_I_load_table[8])(const uint8_t *mem,
                                       const uint32_t addr) = {
    [0x0] = load_byte,  [0x1] = load_h,  [0x2] = load_w,
    [0x3] = load_ubyte, [0x4] = load_uh,
};

// BASIC INTEGER AND LOAD MEMORY INSTRUCTIONS
static void ins_I(const uint32_t instruction, cpudata *cpu) {
  uint8_t opcode = instruction & 0x7F;
  uint8_t rd = (instruction >> 7) & 0x1F;
  uint8_t funct3 = (instruction >> 12) & 0x7;
  uint8_t rs1 = (instruction >> 15) & 0x1F;
  int32_t imm = ((int32_t)(instruction >> 20) & 0xFFF);

  // BASIC INTEGER INSTRUCTIONS IMPLEMENTED
  if (opcode == 0b0010011) {
    switch (funct3) {
    case 0x0:
      cpu->x[rd] = cpu->x[rs1] + imm;
      break;
    case 0x4:
      cpu->x[rd] = cpu->x[rs1] ^ imm;
      break;
    case 0x6:
      cpu->x[rd] = cpu->x[rs1] | imm;
      break;
    case 0x7:
      cpu->x[rd] = cpu->x[rs1] & imm;
      break;
    case 0x1:
      cpu->x[rd] = cpu->x[rs1] << (imm & 0x1F);
      break;
    case 0x5:
      if (((imm >> 5) & 0x7F) == 0x00) {
        cpu->x[rd] = cpu->x[rs1] >> (imm & 0x1F);
      } else if (((imm >> 5) & 0x7F) == 0x20) {
        cpu->x[rd] = (int32_t)cpu->x[rs1] >> (imm & 0x1F);
      }
      break;
    case 0x2:
      cpu->x[rd] = ((int32_t)cpu->x[rs1] < imm) ? 1 : 0;
      break;
    case 0x3:
      cpu->x[rd] = (cpu->x[rs1] < imm) ? 1 : 0;
      break;
    }
  } else if (opcode == 0b0000011) { // LOAD MEMORY INSTRUCTIONS
    cpu->x[rd] = ins_I_load_table[funct3](cpu->mem, (cpu->x[rs1] + imm));
  } else if (opcode == 0b1100111) { // JUMP AND LINK REGISTER INSTRUCTION
    cpu->x[rd] = cpu->pc + 4;
    cpu->pc = cpu->x[rs1] + imm;
    return;
  }
  cpu->pc += 4;
}

// FUNCTION POINTER TYPE
static void (*ins_S_table3[8])(uint8_t *mem, const uint32_t addr,
                               const uint32_t val) = {
    [0x0] = store_byte,
    [0x1] = store_h,
    [0x2] = store_w,
};

static void ins_S(const uint32_t instruction, cpudata *cpu) {
  uint8_t imm4_0 = (instruction >> 7) & 0x1F;
  uint8_t funct3 = (instruction >> 12) & 0x7;
  uint8_t rs1 = (instruction >> 15) & 0x1F;
  uint8_t rs2 = (instruction >> 20) & 0x1F;
  uint8_t imm11_5 = (instruction >> 25) & 0x7F;

  uint16_t imm = imm11_5 << 5 | imm4_0;

  ins_S_table3[funct3](cpu->mem, cpu->x[rs1] + imm, cpu->x[rs2]);

  cpu->pc += 4;
}

// ONE J-INSTRUCTION
static void ins_J(const uint32_t instruction, cpudata *cpu) {
  uint8_t rd = (instruction >> 7) & 0x1F;

  uint8_t imm19_12 = (instruction >> 12) & 0xFF;
  uint8_t imm11 = (instruction >> 20) & 1;
  uint16_t imm10_1 = (instruction >> 21) & 0x3FF;
  uint8_t sign = (instruction >> 31) & 1;

  uint32_t imm = imm10_1 << 1 | imm11 << 11 | imm19_12 << 12;

  if (sign)
    imm |= 0xFFF00000;

  cpu->x[rd] = cpu->pc + 4;
  cpu->pc += imm;
}

// U INSTRUCTIONS
static void ins_U(const uint32_t instruction, cpudata *cpu) {
  uint8_t opcode = instruction & 0x7F;
  uint8_t rd = (instruction >> 7) & 0x1F;
  uint32_t imm = (instruction >> 12);

  if (opcode == 0b0110111) {
    cpu->x[rd] = imm << 12;
  } else if (opcode == 0b0010111) {
    cpu->x[rd] = cpu->pc + (imm << 12);
  }

  cpu->pc += 4;
}

static void (*opcode_table[128])(uint32_t, cpudata *) = {
    [0b0110011] = ins_R,

    [0b0010011] = ins_I, [0b0000011] = ins_I, [0b1100111] = ins_I,

    [0b0100011] = ins_S,

    [0b1100011] = ins_B,

    [0b1101111] = ins_J,

    [0b0110111] = ins_U, [0b0010111] = ins_U,
};

void read_ins(const uint32_t instruction, cpudata *cpu) {
  uint8_t opcode = instruction & 0x7F;

  // ALL THE CURRENTLY IMPLEMENTED INSTRUCTIONS
  opcode_table[opcode](instruction, cpu);
}
