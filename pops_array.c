#include <stdio.h>
#include <stdlib.h>

int main(void) {
  size_t size;
  printf("Enter array size: ");
  scanf("%zu", &size);
  printf("\n");

  int* arr;
  arr = malloc(size * sizeof(int));
  for (int i = 0; i < size; i++) {
    *(arr + i) = i * 10;
  }

  printf("\nResults:\n");
  for (int i = 0; i < size; i++) {
    printf("%d\n", *(arr + i));
  }
  free(arr);
  return 0;
}
