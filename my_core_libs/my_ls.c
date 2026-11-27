#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>

int main(int argc, char* argv[]) {
  DIR* dirp;
  struct stat st;
  struct dirent* entry;
  struct tm lt;
  char date_buf[30];
  char* path;

  if (argc > 2) {
    printf("Usage: %s <pathname>", argv[0]);
    exit(EXIT_FAILURE);
  }

  if (argv[1] != NULL) {
    path = argv[1];
  } else {
    path = ".";
  }

  dirp = opendir(path);
  if (dirp == NULL) {
    perror(path);
    exit(EXIT_FAILURE);
  }

  errno = 0;
  while ((entry = readdir(dirp)) != NULL) {
    if (entry->d_name[0] == '.' &&
        (entry->d_name[1] == '\0' ||
         (entry->d_name[1] == '.' && entry->d_name[2] == '\0'))) {
      continue;
    }
    int exist = fstatat(dirfd(dirp), entry->d_name, &st, AT_SYMLINK_NOFOLLOW);
    if (exist < 0) {
      fprintf(stderr, "%s: not found\n", entry->d_name);
    } else {
      // format st_mtime into date format
      time_t t = st.st_mtime;
      localtime_r(&t, &lt); /* convert to struct tm */
      strftime(date_buf, sizeof date_buf, "%d %b %H:%M", &lt);

      if (S_ISLNK(st.st_mode)) {
        printf("lnk - %s - %s\n", date_buf, entry->d_name);
      } else if (S_ISDIR(st.st_mode)) {
        printf("dir - %s - %s\n", date_buf, entry->d_name);
      } else {
        printf("%10lld - %s - %s\n", (long long)st.st_size, date_buf,
               entry->d_name);
      }
    }
    errno = 0;
  }

  if (errno != 0) {
    perror("readdir");
    closedir(dirp);
    exit(EXIT_FAILURE);
  }
  closedir(dirp);
  return 0;
}
