#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define SIZE 100

int main(int argc, char* argv[]) {
  ssize_t read_count;
  ssize_t write_count;
  int close_code;
  int exit_status = EXIT_SUCCESS;
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  char* fname = argv[1];
  char buf[SIZE];

  int fd = open(fname, O_RDONLY);

  if (fd < 0) {
    perror(fname);
    exit(EXIT_FAILURE);
  }

  while ((read_count = read(fd, buf, SIZE))) {
    if (read_count == -1) {
      if (errno == EINTR) continue;
      perror("read()");
      exit_status = EXIT_FAILURE;
      goto cleanup;
    }

    ssize_t write_remain = read_count;
    ssize_t write_total = 0;
    while (write_total < read_count) {
      write_count = write(STDOUT_FILENO, buf + write_total, write_remain);
      if (write_count == -1) {
        if (errno == EINTR) continue;
        perror("write()");
        exit_status = EXIT_FAILURE;
        goto cleanup;
      }

      if (write_count == 0) {
        errno = EIO;
        perror("write()");
        exit_status = EXIT_FAILURE;
        goto cleanup;
      }
      write_total += write_count;
      write_remain -= write_count;
    }
  }

cleanup:
  close_code = close(fd);
  if (close_code == -1) {
    perror("close()");
    return EXIT_FAILURE;
  }
  return exit_status;
}
