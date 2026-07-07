#include <stdint.h>

struct Packet {
  uint8_t src;
  uint8_t dst;
  uint8_t type;
  char payload[64];
};
