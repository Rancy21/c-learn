
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SIZE 4096

typedef struct {
  char* content;
  size_t capacity;
  size_t offset;
} arena;

int insert_into_output(arena* output, char* buf, size_t buf_len) {
  char* p;
  while (buf_len + output->offset > output->capacity) {
    output->capacity = 2 * output->capacity;

    p = realloc(output->content, output->capacity);

    if (p == NULL) {
      fprintf(stderr, "Error while reallocating output buffer: %s",
              strerror(errno));
      return 1;
    }
    output->content = p;
  }

  char* source = output->content + output->offset;
  for (size_t i = 0; i < buf_len; i++) {
    source[i] = buf[i];
  }

  output->offset = output->offset + buf_len;

  return 0;
}

int main(int argc, char* argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <Filename> <Pattern>\n", argv[0]);
    return EXIT_FAILURE;
  }
  char* fname = argv[1];
  char* pattern = argv[2];
  char buf[SIZE];
  int close_status = 0;
  int exit_status = EXIT_SUCCESS;
  int match_found = 0;
  ssize_t read_count = 0;
  ssize_t remain_write = 0;
  size_t total_write_count = 0;
  ssize_t write_count = 0;
  size_t ptrn_len = strlen(pattern);

  // initialize output buffer
  arena output;
  output.capacity = SIZE;
  output.content = malloc(SIZE * sizeof(char));
  if (output.content == NULL) {
    fprintf(stderr, "Error while initializing output buffer: %s",
            strerror(errno));
    free(output.content);
    return EXIT_FAILURE;
  }
  output.offset = 0;

  int fd = open(fname, O_RDONLY);

  if (fd < 0) {
    perror(fname);
    free(output.content);
    return EXIT_FAILURE;
  }

  while ((read_count = read(fd, buf, SIZE)) != 0) {
    if (read_count == -1) {
      if (errno == EINTR) continue;
      fprintf(stderr, "Error while reading %s: %s\n", fname, strerror(errno));
      exit_status = EXIT_FAILURE;
      goto cleanup;
    }

    size_t line_start = 0;

    for (ssize_t i = 0; i < read_count; i++) {
      char* s = buf + i;

      if (*s == '\n') {
        if (match_found) {
          int status =
              insert_into_output(&output, buf + line_start, i - line_start + 1);
          if (status == 1) {
            exit_status = EXIT_FAILURE;
            goto cleanup;
          }
          match_found = 0;
        }
        line_start = i + 1;
        continue;
      }

      char* p = pattern;

      if (*s++ == *p++ && ((ssize_t)ptrn_len + i) <= read_count) {
        match_found = 1;
        while (*p != '\0') {
          if (*p++ != *s++) {
            match_found = 0;
            break;
          }
        }
      }
    }

    if (output.offset > SIZE) {
      remain_write = output.offset;

      while (total_write_count < output.offset) {
        write_count = write(STDOUT_FILENO, output.content + total_write_count,
                            remain_write);
        if (write_count == -1) {
          if (errno == EINTR) continue;
          fprintf(stderr, "Error while writing to %s: %s", fname,
                  strerror(errno));
          exit_status = EXIT_FAILURE;
          goto cleanup;
        }

        if (write_count == 0) {
          errno = EIO;
          fprintf(stderr, "Error while writing to %s: %s", fname,
                  strerror(errno));
          exit_status = EXIT_FAILURE;
          goto cleanup;
        }

        remain_write -= write_count;
        total_write_count += write_count;
      }
      output.offset = 0;
    }
  }

  if (output.offset > 0) {
    remain_write = output.offset;

    while (total_write_count < output.offset) {
      write_count = write(STDOUT_FILENO, output.content + total_write_count,
                          remain_write);
      if (write_count == -1) {
        if (errno == EINTR) continue;
        fprintf(stderr, "Error while writing to %s: %s", fname,
                strerror(errno));
        exit_status = EXIT_FAILURE;
        goto cleanup;
      }

      if (write_count == 0) {
        errno = EIO;
        fprintf(stderr, "Error while writing to %s: %s", fname,
                strerror(errno));
        exit_status = EXIT_FAILURE;
        goto cleanup;
      }

      remain_write -= write_count;
      total_write_count += write_count;
    }
    output.offset = 0;
  }

cleanup:
  free(output.content);
  close_status = close(fd);
  if (close_status) {
    fprintf(stderr, "Error while closing %s's file descriptor: %s", fname,
            strerror(errno));
    return EXIT_FAILURE;
  }
  return exit_status;
}
