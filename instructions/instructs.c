#include <stdio.h>

void print_sep_instructionI(uint32_t instruction){
	for(int i = 31; i > -1; i--){
		printf("%u", (instruction >> i) & 1);
		if(i == 20){printf(" ");}
		if(i == 15){printf(" ");}
		if(i == 12){printf(" ");}
		if(i == 7){printf(" ");}
	}
	printf("\n");
}

void print_sep_instructionR(uint32_t instruction){
	for(int i = 31; i > -1; i--){
		printf("%u", (instruction >> i) & 1);
		if(i == 25){printf(" ");}
		if(i == 20){printf(" ");}
		if(i == 15){printf(" ");}
		if(i == 12){printf(" ");}
		if(i == 7){printf(" ");}
	}
	printf("\n");
}

void ins_I(uint32_t instruction, cpudata *cpu){
	uint8_t rd = (instruction >> 7) & 0x1F;
	uint8_t funct3 = (instruction >> 12) & 0x7;
	uint8_t rs1 = (instruction >> 15) & 0x1F;
	int32_t imm = (int32_t)((instruction >> 20) & 0xFFF);
	if (imm & 0x800) imm |= 0xFFFFF000;

	print_sep_instructionI(instruction);

	if(rd == 0){printf("CANNOT WRITE TO REGISTER x0"); EXIT_FAILURE;}

	switch (funct3){
		case 0x0:
			cpu->x[rd] = cpu->x[rs1] + imm;
			break;
	}
	cpu->pc += 4;
}

void ins_R(uint32_t instruction, cpudata *cpu){
	uint8_t rd = (instruction >> 7) & 0x1F;
	uint8_t funct3 = (instruction >> 12) & 0x7;
	uint8_t rs1 = (instruction >> 15) & 0x1F;
	uint8_t rs2 = (instruction >> 20) & 0x1F;
	uint8_t funct7 = (instruction >> 25) & 0x7F;

	print_sep_instructionR(instruction);

	if(rd == 0){printf("CANNOT WRITE TO REGISTER x0"); EXIT_FAILURE;}

	switch (funct3){
		case 0x0:
			cpu->x[rd] = cpu->x[rs1] * cpu->x[rs2];
			break;
	}
	cpu->pc += 4;
}

void ins_B(uint32_t instruction, cpudata *cpu){
	uint8_t funct3 = (instruction >> 12) & 0x7;
	uint8_t rs1 = (instruction >> 15) & 0x1F;
	uint8_t rs2 = (instruction >> 20) & 0x1F;

	//Reading the imm
	//As its's divided into parts and saved separately
	uint8_t imm12 = (instruction >> 31) & 0x1;
	uint8_t imm10_5 = (instruction >> 25) & 0x3F;
	uint8_t imm11 = (instruction >> 7) & 0x1;
	uint8_t imm4_1 = (instruction >> 8) & 0xF;

	uint32_t imm = (imm12 << 12) |
			(imm11 << 11) |
			(imm10_5 << 5) |
			(imm4_1 << 1);


	switch(funct3){
		case 0x0:
			if(rs1 == rs2){cpu->pc += imm;}
			break;
		case 0x1:
			if(rs1 != rs2){cpu->pc += imm;}
			break;
		case 0x4:
			if(rs1 < rs2){cpu->pc += imm;}
			break;
	}
}

//Reads the opcode and moves to the correct instruction set
void reader(uint32_t instruction, cpudata *cpu){
	uint8_t opcode = instruction & 0x7F;
	switch (opcode){
		case 0x33: 
			ins_R(instruction, cpu);
			break;
		case 0x13:
			ins_I(instruction, cpu);
			break;
		case 0x63:
			ins_B(instruction, cpu);
			break;
	}
}

