#include <stdint.h>

typedef struct {
  uint32_t x[32];
  uint32_t pc;

  // FOUR MEGABYTES
  uint8_t mem[4 * 1024 * 1024];
} cpudata;

cpudata CPU_init();
