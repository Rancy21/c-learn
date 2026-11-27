#include <stdio.h>

int main(void) {
  int numbers[] = {10, 30, 49, 99};
  int* p = numbers;
  int position = 2;
  printf("number at the %dth place: %d", position + 1, *(p + position));
  return 0;
}
