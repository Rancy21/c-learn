#include <endian.h>
#include <stdalign.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define arena_alloc(arena, type, count) \
  (type*)alloc_space(arena, sizeof(type) * count, alignof(type))

typedef struct {
  size_t capacity;
  size_t offset;
  unsigned char* memory;
} Arena;

size_t align_offset(size_t offset, size_t alignment) {
  size_t padding = (alignment - (offset % alignment)) % alignment;

  return offset + padding;
}

void* alloc_space(Arena* arena, size_t size, size_t alignment) {
  arena->offset = align_offset(arena->offset, alignment);

  if ((arena->offset + size) > arena->capacity) {
    fprintf(stderr, "Unable to allocate: buffer overflow\n");
    return NULL;
  }

  void* p = arena->memory + arena->offset;

  arena->offset = arena->offset + size;

  return p;
}

void reset_arena(Arena* arena) { arena->offset = 0; }

int main() {
  Arena arena = {.capacity = 64, .offset = 0};

  arena.memory = malloc(arena.capacity * sizeof(char));

  int* p = arena_alloc(&arena, int, 2);

  printf("capacity: %zu, offset: %zu\n", arena.capacity, arena.offset);

  p[0] = 1;
  p[1] = 5;

  printf("second element in p is %d", p[1]);

  int* q = arena_alloc(&arena, int, 16);
  if (q == NULL) {
    fprintf(stderr, "pointer q is null\n");
    free(arena.memory);
    return 1;
  }

  free(arena.memory);
}
