#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void check(unsigned char condition, const char* func, int line) {
  if (condition) return;
  perror(func);
  fprintf(stderr, "%s failed in file %s at line # %d\n", func, __FILE__,
          line - 1);
  exit(1);
}

void reset(int** chunks, size_t* capacity, size_t* count) {
  free(*chunks);
  *capacity = 3;
  *count = 0;
  *chunks = malloc(*capacity * sizeof(int));
}

void add_byte(int** chunks, int byte, size_t* capacity, size_t* count) {
  if (*count == *capacity) {
    *capacity = *capacity * 2;
    int* temp = realloc(*chunks, *capacity * sizeof(int));
    if (temp == NULL) {
      perror("Unable to extend chunks");
      exit(EXIT_FAILURE);
    }
    *chunks = temp;
  }

  *chunks[*count] = byte;
  *count += 1;
}

void print_line(int* line, size_t count) {
  printf("Offset: 0x%x - 0b%b\================\n", *line, *line, line);
}

int main(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Usage: %s <filename>", argv[0]);
    return 1;
  }

  size_t capacity = 3;
  size_t count = 0;

  char* fname = argv[1];

  FILE* file = fopen(fname, "rb");
  check(file != NULL, "fopen()", __LINE__);

  int* chunks = malloc(10 * sizeof(int));
  int byte;

  fclose(file);
  return 0;
}
