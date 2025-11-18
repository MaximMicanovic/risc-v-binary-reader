#include <stdint.h>

// STORING INTO CPU REGISTERS
uint32_t load_byte(const uint8_t *mem, const uint32_t addr);
uint32_t load_h(const uint8_t *mem, const uint32_t addr);
uint32_t load_w(const uint8_t *mem, const uint32_t addr);
uint32_t load_ubyte(const uint8_t *mem, const uint32_t addr);
uint32_t load_uh(const uint8_t *mem, const uint32_t addr);

// STORING INTO MEMORY
void store_byte(uint8_t *mem, const uint32_t addr, const uint32_t val);
void store_h(uint8_t *mem, const uint32_t addr, const uint32_t val);
void store_w(uint8_t *mem, const uint32_t addr, const uint32_t val);
