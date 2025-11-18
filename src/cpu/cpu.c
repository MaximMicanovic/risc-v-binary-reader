#include "cpu.h"
#include <stdint.h>

cpudata CPU_init() {
  cpudata cpu = {0};
  // STACKPOINTER INIT
  cpu.x[2] = 4 * 1024 * 1024;
  return cpu;
}
