#include <stdio.h>

size_t my_strlen(const char* s) {
  size_t len = 0;
  while (*s++ != '\0') {
    len++;
  }
  return len;
}

char* my_strcpy(char* dest, const char* src) {
  char* d = dest;
  while ((*dest++ = *src++) != '\0') {
  }
  return d;
}

int main(void) {
  char source[] = "Hello, Systems Programming!";
  char buffer[50];  // Make sure it's big enough!

  // Test your functions
  my_strcpy(buffer, source);

  printf("Source: %s\n", source);
  printf("Buffer: %s\n", buffer);
  printf("Length: %zu\n", my_strlen(buffer));
}
