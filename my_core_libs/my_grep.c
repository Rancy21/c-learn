#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SIZE 4096
#define MATCH 0
#define NO_MATCH 1
#define ERROR 2

struct Buffer {
  char* content;
  size_t capacity;
  size_t offset;
};

typedef struct Buffer line_buffer;
typedef struct Buffer output_buffer;

int append_to_line(line_buffer* line, const char* data, size_t data_len) {
  char* p;
  while (data_len > line->capacity - line->offset - 1) {
    if (line->capacity > SIZE_MAX / 2) {
      fprintf(stderr, "Buffer capacity overflow\n");
      return 1;
    }
    p = realloc(line->content, line->capacity * 2);
    if (p == NULL) {
      fprintf(stderr, "Error while reallocating output buffer: %s\n",
              strerror(errno));
      return 1;
    }
    line->content = p;
    line->capacity = line->capacity * 2;
  }

  char* source = line->content + line->offset;
  for (size_t i = 0; i < data_len; i++) {
    source[i] = data[i];
  }
  line->offset = line->offset + data_len;

  return 0;
}

int write_to_stdout(const char* content, size_t bytes_count) {
  size_t remaining_write = bytes_count;
  size_t total_write = 0;
  ssize_t write_count;
  while (remaining_write > 0) {
    write_count = write(STDOUT_FILENO, content + total_write, remaining_write);
    if (write_count == 0) {
      errno = EIO;
      fprintf(stderr, "Error while writing to stdout: %s", strerror(errno));
      return 1;
    }

    if (write_count == -1) {
      if (errno == EINTR) continue;
      fprintf(stderr, "Error while writing to stdout: %s", strerror(errno));
      return 1;
    }
    total_write += write_count;
    remaining_write -= write_count;
  }
  return 0;
}

int append_to_output(output_buffer* output, line_buffer* line) {
  int write_status = 0;
  // check if line fits in the remaining
  if (line->offset > output->capacity - output->offset) {
    // if line does not fit. Flush the output buffer
    if ((write_status = write_to_stdout(output->content, output->offset)) ==
        1) {
      return 1;
    }

    output->offset = 0;

    if (line->offset > output->capacity) {
      // if line does not fit in the empty output buffer. Directly write line to
      // stdout
      return write_to_stdout(line->content, line->offset);
    }
  }
  memcpy(output->content + output->offset, line->content, line->offset);
  output->offset = output->offset + line->offset;
  return 0;
}

int main(int argc, char* argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <Filename> <Pattern>\n", argv[0]);
    return ERROR;
  }

  char* fname = NULL;
  const char* pattern = argv[2];
  char buf[SIZE];
  int append_status = 0;
  int close_status = 0;
  int exit_status = NO_MATCH;
  int write_status = 0;
  line_buffer line = {0};
  ssize_t read_count = 0;
  output_buffer output = {0};

  fname = argv[1];

  int fd = open(fname, O_RDONLY);

  if (fd < 0) {
    perror(fname);
    return ERROR;
  }

  // Initialize line buffer
  line.capacity = SIZE + 1;  // add one extra byte for the null terminator
  line.offset = 0;
  line.content = malloc(SIZE * sizeof(char) + 1);
  if (line.content == NULL) {
    fprintf(stderr, "Error while initializing output buffer: %s\n",
            strerror(errno));
    exit_status = ERROR;
    goto cleanup;
  }

  // Initialize output buffer
  output.capacity = SIZE;
  output.offset = 0;
  output.content = malloc(SIZE * sizeof(char));
  if (output.content == NULL) {
    fprintf(stderr, "Error while initializing output buffer: %s\n",
            strerror(errno));
    exit_status = ERROR;
    goto cleanup;
  }

  while ((read_count = read(fd, buf, SIZE)) != 0) {
    if (read_count == -1) {
      if (errno == EINTR) continue;
      fprintf(stderr, "Error while reading %s: %s\n", fname, strerror(errno));
      exit_status = ERROR;
      goto cleanup;
    }
    size_t line_start = 0;
    for (size_t i = 0; i < (size_t)read_count; i++) {
      if (buf[i] == '\n') {
        int append_status =
            append_to_line(&line, buf + line_start, i - line_start + 1);
        if (append_status == 1) {
          exit_status = ERROR;
          goto cleanup;
        }

        line.content[line.offset] = '\0';
        line_start = i + 1;

        if (strstr(line.content, pattern) != NULL) {
          exit_status = MATCH;
          // printf("%s", line.content);
          if ((append_status = append_to_output(&output, &line)) == 1) {
            exit_status = ERROR;
            goto cleanup;
          }
        }

        line.offset = 0;
      }
    }
    if (line_start < (size_t)read_count) {
      append_status =
          append_to_line(&line, buf + line_start, read_count - line_start);
      if (append_status == 1) {
        exit_status = ERROR;
        goto cleanup;
      }
    }
  }

  if (line.offset > 0) {
    if ((append_status = append_to_line(&line, "\n", 1)) == 1) {
      exit_status = ERROR;
      goto cleanup;
    }
    line.content[line.offset] = '\0';
    if (strstr(line.content, pattern) != NULL) {
      exit_status = MATCH;
      // printf("%s", line.content);
      if ((append_status = append_to_output(&output, &line)) == 1) {
        exit_status = ERROR;
        goto cleanup;
      }
    }
  }

  if (output.offset > 0) {
    if ((write_status = write_to_stdout((const char*)output.content,
                                        output.offset)) == 1) {
      exit_status = ERROR;
      goto cleanup;
    }
  }

cleanup:
  free(line.content);
  free(output.content);
  close_status = close(fd);
  if (close_status == -1) {
    fprintf(stderr, "Error while closing %s's file descriptor: %s\n", fname,
            strerror(errno));
    return ERROR;
  }
  return exit_status;
}
