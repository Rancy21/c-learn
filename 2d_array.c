
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  int rows = 4;
  int cols = 4;

  // Step 1: Allocate the array of row pointers (int **)
  int** matrix = malloc(rows * sizeof(int*));
  if (matrix == NULL) {
    perror("Failed to allocate row pointers");
    return 1;
  }

  // Step 2: Allocate each individual row (int *)
  for (int i = 0; i < rows; i++) {
    matrix[i] = malloc(cols * sizeof(int));
    if (matrix[i] == NULL) {
      perror("Failed to allocate row data");
      // Clean up already allocated rows before exiting!
      for (int j = 0; j < i; j++) {
        free(matrix[j]);
      }
      free(matrix);
      return 1;
    }
  }

  // Populate and use the matrix using standard 2D indexing
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      matrix[i][j] = i * cols + j;
      printf("%2d ", matrix[i][j]);
    }
    printf("\n");
  }

  // Step 3: Free memory in REVERSE order!
  // First, free each individual row
  for (int i = 0; i < rows; i++) {
    free(matrix[i]);
  }
  // Finally, free the array of row pointers
  free(matrix);

  return 0;
}
