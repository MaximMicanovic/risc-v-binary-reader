#include <stdio.h>
#include <stdint.h>
#include <stdlib.h> 

//From dec to bin

typedef struct{
	uint64_t x[32];
	uint64_t y[32];
	uint64_t pc;
}cpudata;

void print_instruction(uint32_t ins, int amount){
	for(int i = amount; i > -1; i--){
		printf("%u", (ins >> i) & 1);
		if(i % 4 == 0){ printf(" "); }
	}
	printf("\n");
}

void swap(uint8_t *a, uint8_t *b){
	*a ^= *b;
	*b ^= *a;
	*a ^= *b;
}
	

int main(){
	cpudata cpu = {0};
	cpu.x[0] = 0;
	cpu.pc = 0;
	
	uint32_t instruction;
	size_t n;

	FILE *f = fopen("program.bin", "rb");
	if(!f){
		perror("fopen");
		return 1;
	}


	uint8_t buf[4];
	while(fread(buf, 1, 4, f) == 4) {
		instruction = (uint32_t)buf[0]       // least significant byte
					| ((uint32_t)buf[1] << 8)
					| ((uint32_t)buf[2] << 16)
					| ((uint32_t)buf[3] << 24);

		print_instruction(instruction);
		reader(instruction, &cpu);  // feed into the emulator

		for(int i = 0; i < 32; i++){
			printf("%lu\n", cpu.x[i]);
		}

	}

	fclose(f);
	
	EXIT_SUCCESS;
}
