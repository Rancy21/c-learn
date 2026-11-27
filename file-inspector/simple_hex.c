#include <ctype.h>
#include <stddef.h>
#include <stdio.h>

#define OFFSET 5

int main(int argc, char* argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage %s <filename>", argv[0]);
    return 1;
  }
  unsigned int count = 0;

  unsigned char byte[OFFSET];

  char* fname = argv[1];

  FILE* file = fopen(fname, "rb");
  if (file == NULL) {
    perror("Unable to read file");
    return 1;
  }

  size_t write_count;
  while ((write_count = fread(byte, sizeof(unsigned char), OFFSET, file)) > 0) {
    printf("%05x ", count);
    for (size_t i = 0; i < write_count; i++) {
      printf("0x%02x ", byte[i]);
    }

    for (size_t i = 0; i < write_count; i++) {
      printf("%c ", isprint(byte[i]) ? byte[i] : '.');
    }

    printf("\n");
    count += write_count;
  }

  return 0;
  fclose(file);
}
