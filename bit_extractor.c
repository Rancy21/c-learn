#include <stdio.h>

#define FLAG_READY (1 << 0)
#define FLAG_ERROR (1 << 1)
#define FLAG_VERBOSE (1 << 2)
#define FLAG_ACTIVE (1 << 3)

int main(void) {
  unsigned char status = 0;
  status |= FLAG_READY | FLAG_VERBOSE;

  printf("status in hex: %05x\n", status);
  if (status & FLAG_VERBOSE) {
    printf("flag_verbose activated\n");
  }
  if (status & FLAG_READY) {
    printf("flag_ready activated\n");
  }
  if (status & FLAG_ERROR) {
    printf("flag_error is activated\n");
  }

  // Clearing flag_verbose and checking
  status &= ~FLAG_VERBOSE;

  printf("flag_verbose is %s",
         status & FLAG_VERBOSE ? "still activated" : "not activated");
}
