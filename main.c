#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
  cpudata cpu = {0};
  cpu.x[2] = 4 * 1024 * 1024; // THE MAX OF THE RAM AS IT'S THE STACK POINTER
  cpu.pc = 0;

  uint32_t instruction;
  size_t n;

  FILE *f = fopen("program.bin", "rb");
  if (!f) {
    perror("fopen");
    return 1;
  }

  uint8_t buf[4];
  while (fread(buf, 1, 4, f) == 4) {
    instruction = (uint32_t)buf[0] // least significant byte
                  | ((uint32_t)buf[1] << 8) | ((uint32_t)buf[2] << 16) |
                  ((uint32_t)buf[3] << 24);

    print_instruction(instruction);
    reader(instruction, &cpu); // feed into the emulator

    for (int i = 0; i < 32; i++) {
      printf("%lu\n", cpu.x[i]);
    }
  }

  fclose(f);

  EXIT_SUCCESS;
}
