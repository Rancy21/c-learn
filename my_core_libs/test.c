#include <stdio.h>
#include <time.h>

int main() {
  long current_time;
  time(&current_time);

  struct tm* t = localtime(&current_time);
  char buffer[30];

  strftime(buffer, sizeof(buffer), "%d %b %Y %H:%M", t);

  printf("Current time: %s\n", buffer);
}
