#include <stddef.h>
#include <stdio.h>

typedef struct {
  int age;
  long bob;
  char a;
} Test;

size_t align_addr(size_t size) {
  if (size <= 4) {
    return 4;
  } else if (size <= 8) {
    return 8;
  } else if (size <= 16) {
    return 16;
  } else {
    return (size + 15) & ~15;
  }
  return 0;
}
int main() {
  printf("size of test: %zu", align_addr(67));
  return 0;
}
