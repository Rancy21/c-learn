#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define FLAG_ACTIVE (1 << 0)
#define FLAG_LOCKED (1 << 1)
#define FLAG_VIP (1 << 2)
#define FLAG_VERIFIED (1 << 3)

typedef struct {
  unsigned int id;
  char name[30];
  unsigned char flags;
  float balance;
} Record;

void add_record(Record** registry, size_t* capacity, size_t* count,
                Record new_record) {
  if (*count == *capacity) {
    *capacity = *capacity * 2;
    *registry = realloc(*registry, *capacity * sizeof(Record));

    if (*registry == NULL) {
      perror("Unable to extend registry capacity");
      return;
    }
  }

  (*registry)[*count] = new_record;
  *count += 1;
}

void check(unsigned char condition, const char* func, int line) {
  if (condition) return;
  perror(func);
  fprintf(stderr, "%s failed in file %s at line # %d\n", func, __FILE__,
          line - 1);
  exit(1);
}
int main(int argc, char* argv[]) {
  size_t capacity = 2;
  size_t count = 0;
  if (argc != 2) {
    printf("Usage: %s <filename>", argv[0]);
    return 1;
  }

  const char* fname = argv[1];

  Record* registry = malloc(capacity * sizeof(Record));
  check(registry != NULL, "malloc()", __LINE__);

  Record r1 = {1, "Alice", FLAG_ACTIVE | FLAG_VIP, 1500.50f};
  Record r2 = {2, "Bob", FLAG_ACTIVE, 250.00f};

  add_record(&registry, &capacity, &count, r1);
  add_record(&registry, &capacity, &count, r2);

  // read from file and write registry inside
  FILE* file = fopen(fname, "wb");
  check(file != NULL, "fopen()", __LINE__);
  fwrite(registry, sizeof(Record), count, file);
  fclose(file);

  // Now read the file and print the the second record

  file = fopen(fname, "rb");

  // move the begining the second record
  fseek(file, sizeof(Record), SEEK_SET);

  Record second_record;
  const int read_count = fread(&second_record, sizeof(Record), 1, file);
  check(read_count == 1, "fread()", __LINE__);

  printf("%d\n==============\nname: %s\nflags: %04b\nbalance: %2f\n",
         second_record.id, second_record.name, second_record.flags,
         second_record.balance);

  free(registry);
  fclose(file);
  return 0;
}
