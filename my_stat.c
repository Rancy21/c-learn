#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char* argv[]) {
  if (argc < 2) {
    printf("Usage: %s <filename>.\n", argv[0]);
    exit(EXIT_FAILURE);
  }
  int i, exists;
  struct stat buf;

  for (i = 1; i < argc; i++) {
    exists = stat(argv[i], &buf);
    if (exists < 0) {
      fprintf(stderr, "%s not found\n", argv[i]);
    } else {
      printf("%10ld %s\n", buf.st_size, argv[i]);
    }
  }

  return 0;
}
