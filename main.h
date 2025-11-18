



void ins_B(uint32_t instruction, cpudata *cpu) {
  uint8_t funct3 = (instruction >> 12) & 0x7;
  uint8_t rs1 = (instruction >> 15) & 0x1F;
  uint8_t rs2 = (instruction >> 20) & 0x1F;

  // Reading the imm
  // As its's divided into parts and saved separately
  uint8_t imm12 = (instruction >> 31) & 0x1;
  uint8_t imm10_5 = (instruction >> 25) & 0x3F;
  uint8_t imm11 = (instruction >> 7) & 0x1;
  uint8_t imm4_1 = (instruction >> 8) & 0xF;

  uint32_t imm = (imm12 << 12) | (imm11 << 11) | (imm10_5 << 5) | (imm4_1 << 1);

  switch (funct3) {
  case 0x0:
    if (rs1 == rs2) {
      cpu->pc += imm;
    }
    break;
  case 0x1:
    if (rs1 != rs2) {
      cpu->pc += imm;
    }
    break;
  case 0x4:
    if (rs1 < rs2) {
      cpu->pc += imm;
    }
    break;
  }
}at to bind keyword completions to
