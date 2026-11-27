
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int id;
} Node;

void create_leak(void) {
  // BUG 1: Memory Leak
  // We allocate 100 integers on the heap but never call free() before
  // returning.
  int* leaked_buffer = malloc(100 * sizeof(int));
  leaked_buffer[0] = 42;
}

void trigger_use_after_free(void) {
  Node* n = malloc(sizeof(Node));
  n->id = 99;

  // Free the memory block
  free(n);

  // BUG 2: Use-After-Free
  // We attempt to read data from a pointer whose memory has already been
  // released.
  printf("Accessing freed node ID: %d\n", n->id);
}

int main(void) {
  printf("Starting buggy program...\n");
  create_leak();
  trigger_use_after_free();
  printf("Program finished successfully?\n");
  return 0;
}
