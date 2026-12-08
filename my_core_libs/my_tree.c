
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define PATH_SIZE 4096

typedef struct {
  char* content;
  size_t capacity;
} path_buffer;

int tree(char* path, int depth) {
  DIR* dirp;
  path_buffer dir_path;
  struct dirent* entry;
  struct stat st;
  int status = 0;

  dir_path.capacity = PATH_SIZE;
  dir_path.content = malloc(PATH_SIZE);

  if (dir_path.content == NULL) {
    fprintf(stderr, "Error while initializing path buffer: %s\n",
            strerror(errno));
    return EXIT_FAILURE;
  }

  dirp = opendir(path);

  if (dirp == NULL) {
    perror(path);
    free(dir_path.content);
    return EXIT_FAILURE;
  }

  errno = 0;
  while ((entry = readdir(dirp)) != NULL) {
    if (entry->d_name[0] == '.' &&
        (entry->d_name[1] == '\0' ||
         (entry->d_name[1] == '.' && entry->d_name[2] == '\0')))
      continue;

    int exist = fstatat(dirfd(dirp), entry->d_name, &st, AT_SYMLINK_NOFOLLOW);
    if (exist < 0) {
      fprintf(stderr, "%s: %s\n", entry->d_name, strerror(errno));
      status = 1;
    } else {
      if (depth > 0) {
        for (int i = 0; i < depth; i++) {
          printf("--------------------");
        }
      }
      if (S_ISDIR(st.st_mode)) {
        int write_count = 0;
        while (1) {
          write_count = snprintf(dir_path.content, dir_path.capacity, "%s/%s",
                                 path, entry->d_name);
          if (write_count < 0) {
            fprintf(stderr, "Error while producing formatted output: %s\n",
                    strerror(errno));
            status = 1;
            goto cleanup;
          }
          if ((size_t)write_count < dir_path.capacity) {
            break;
          }
          if (dir_path.capacity > SIZE_MAX / 2) {
            fprintf(stderr, "Path buffer capacity overflow\n");
            status = 1;
            goto cleanup;
          }

          char* p = realloc(dir_path.content, dir_path.capacity * 2);
          if (p == NULL) {
            fprintf(stderr, "Error while reallocating path buffer: %s",
                    strerror(errno));
            status = 1;
            goto cleanup;
          }
          dir_path.content = p;
          dir_path.capacity = dir_path.capacity * 2;
        }

        printf("%s/ ->\n", entry->d_name);
        if ((tree(dir_path.content, depth + 1)) > 0) {
          fprintf(stderr, "Could not traverse directory: %s", dir_path.content);
          status = 1;
        }
      } else {
        printf("%s\n", entry->d_name);
      }
    }
    errno = 0;
  }
  if (errno != 0) {
    fprintf(stderr, "tree: Error while traversing directory(%s)\n",
            strerror(errno));
    status = 1;
  }

cleanup:
  if ((closedir(dirp)) < 0) {
    fprintf(stderr, "tree: failed to close directory(%s)", strerror(errno));
    status = 1;
  }
  free(dir_path.content);
  return status;
}
int main(int argc, char* argv[]) {
  char* path = NULL;
  int status = 0;

  if (argc > 2) {
    fprintf(stderr, "Usage: %s <Pathname>\n", argv[0]);
    return EXIT_FAILURE;
  }

  if (argv[1] != NULL) {
    path = argv[1];
  } else {
    path = ".";
  }

  if ((status = tree(path, 0)) > 0) {
    return EXIT_FAILURE;
  }
  return 0;
}
