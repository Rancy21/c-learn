#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SIZE 4096

int main(int argc, char* argv[]) {
  char buf[SIZE];
  char* fname = NULL;
  int close_status;
  int count_lines = 0;
  int count_words = 0;
  int count_bytes = 0;
  int exit_status = EXIT_SUCCESS;
  int fname_found = 0;
  int i;
  int in_word = 0;
  int printed_count = 0;
  size_t bytes_count = 0;
  size_t lines_count = 0;
  size_t words_count = 0;
  ssize_t read_count = 0;
  if (argc < 2) {
    fprintf(
        stderr,
        "Usage: %s [-clw] <filename>\n\nTry %s --help for more information\n",
        argv[0], argv[0]);
    return EXIT_FAILURE;
  }

  if (strcmp(argv[1], "--help") == 0) {
    printf(
        "Usage: %s [-clw] <filename>\nPrint words, lines, and bytes counts "
        "Example: %s -c -l -w file.txt\n\n"
        "for a given file\n\nUse the options below to control which output to "
        "print\n"
        "-c: Print the bytes counts\n"
        "-l: Print lines counts\n"
        "-w: Print the word counts\n",
        argv[0], argv[0]);

    return EXIT_SUCCESS;
  }
  for (i = 1; i < argc; i++) {
    char* p = argv[i];
    if (p[0] == '-') {
      if (p[1] != '\0') {
        while (*(++p) != '\0') {
          if (*p == 'c') {
            count_bytes = 1;
          } else if (*p == 'l') {
            count_lines = 1;
          } else if (*p == 'w') {
            count_words = 1;
          } else {
            fprintf(stderr,
                    "wc: invalid option '%s'\n\nTry %s --help for more "
                    "information\n",
                    argv[i], argv[0]);
            return EXIT_FAILURE;
          }
        }
      } else {
        fprintf(stderr,
                "Usage: %s [-clw] <filename>\n\nTry %s --help for more "
                "information\n",
                argv[0], argv[0]);
        return EXIT_FAILURE;
      }

    } else {
      if (fname_found != 0) {
        fprintf(stderr,
                "Usage: %s [-clw] <filename>\n\nTry %s --help for more "
                "information\n",
                argv[0], argv[0]);
        return EXIT_FAILURE;
      }
      fname = argv[i];
      fname_found = 1;
    }
  }

  if (fname_found == 0) {
    fprintf(stderr,
            "Usage: %s [-clw] <filename>\n\nTry %s --help for more "
            "information\n",
            argv[0], argv[0]);
    return EXIT_FAILURE;
  }

  int fd = open(fname, O_RDONLY);

  if (fd < 0) {
    perror(fname);
    return EXIT_FAILURE;
  }

  while ((read_count = read(fd, buf, SIZE)) != 0) {
    if (read_count == -1) {
      if (errno == EINTR) continue;
      perror("Error while reading from file");
      exit_status = EXIT_FAILURE;
      goto cleanup;
    }

    for (ssize_t i = 0; i < read_count; i++) {
      if (buf[i] == '\n') {
        lines_count++;
      }

      if ((isspace((unsigned char)buf[i])) != 0) {
        in_word = 0;
      } else if (!in_word) {
        in_word = 1;
        words_count++;
      }
    }
    bytes_count += read_count;
  }

  if (count_lines != 0 || count_words != 0 || count_bytes != 0) {
    if (count_lines != 0) {
      printf("%zu", lines_count);
      printed_count++;
    }
    if (count_words != 0) {
      if (printed_count > 0) printf(" ");
      printf("%zu", words_count);
      printed_count++;
    }
    if (count_bytes != 0) {
      if (printed_count > 0) printf(" ");
      printf("%zu", bytes_count);
    }
  } else {
    printf("%zu %zu %zu", lines_count, words_count, bytes_count);
  }

  printf(" %s\n", fname);

cleanup:
  close_status = close(fd);
  if (close_status == -1) {
    perror("Error while closing file descriptor");
    return EXIT_FAILURE;
  }
  return exit_status;
}
