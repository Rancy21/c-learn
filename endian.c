#include <stdint.h>
#include <stdio.h>

int main(void) {
  uint32_t num = 0x01020304;
  unsigned char *ptr = (unsigned char *)&num;
  printf("full 32-bit number: %x\n", num);
  printf("first byte: %02x\n", ptr[0]);

  if (ptr[0] == 0x04) {
    printf("Little Endian");
  } else {
    printf("Big Endian");
  }
  return 0;
}
