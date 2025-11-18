#include <stdint.h>

// LOADING INTO CPU REGISTER
uint32_t load_byte(const uint8_t *mem, const uint32_t addr) {
  return (uint32_t)(int32_t)(int8_t)mem[addr];
}

uint32_t load_h(const uint8_t *mem, const uint32_t addr) {
  uint16_t val = mem[addr] | mem[addr + 1] << 8;
  return (uint32_t)(int32_t)(int16_t)val;
}

uint32_t load_w(const uint8_t *mem, const uint32_t addr) {
  uint32_t val = mem[addr] | mem[addr + 1] << 8 | mem[addr + 2] << 16 |
                 mem[addr + 3] << 24;
  return (uint32_t)(int32_t)val;
}

uint32_t load_ubyte(const uint8_t *mem, const uint32_t addr) {
  return (uint32_t)mem[addr];
}

uint32_t load_uh(const uint8_t *mem, const uint32_t addr) {
  uint16_t val = mem[addr] | mem[addr + 1] << 8;
  return (uint32_t)val;
}

// STORING INTO MEMORY
void store_byte(uint8_t *mem, const uint32_t addr, const uint32_t val) {
  mem[addr] = val;
}

void store_h(uint8_t *mem, const uint32_t addr, const uint32_t val) {
  mem[addr] = val;
  mem[addr + 1] = (val >> 8);
}

void store_w(uint8_t *mem, const uint32_t addr, const uint32_t val) {
  mem[addr] = val;
  mem[addr + 1] = (val >> 8);
  mem[addr + 2] = (val >> 16);
  mem[addr + 3] = (val >> 24);
}
