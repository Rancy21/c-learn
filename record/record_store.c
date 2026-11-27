#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define FLAG_ACTIVE (1 << 0)
#define FLAG_LOCKED (1 << 1)
#define FLAG_VIP (1 << 2)
#define FLAG_VERIFIED (1 << 3)

typedef struct {
  unsigned int id;
  char name[32];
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

void toggle_flag(Record* r, unsigned char flag_mask, int enable) {
  if (enable) {
    r->flags |= flag_mask;
  } else {
    r->flags &= ~flag_mask;
  }
}

void print_matching_records(const Record* registry, size_t count,
                            unsigned char required_flags) {
  printf("record matching the flags(%04b): \n", required_flags);
  for (int i = 0; i < count; i++) {
    Record record = registry[i];
    if (record.flags & required_flags) {
      printf("%d\n========\nname: %s\nbalance: %f\n\n", record.id, record.name,
             record.balance);
    }
  }
}

int main(void) {
  size_t capacity = 2;
  size_t count = 0;

  Record* registry = malloc(capacity * sizeof(Record));
  if (registry == NULL) {
    perror("Allocation failed");
    return 1;
  }

  Record r1 = {1, "Alice", FLAG_ACTIVE | FLAG_VIP, 1500.50f};
  Record r2 = {2, "Bob", FLAG_ACTIVE, 250.00f};
  Record r3 = {3, "Charlie", FLAG_LOCKED | FLAG_VERIFIED, 50.00f};

  // Add records and test resizing (capacity starts at 2, adding 3 records
  // triggers reallocation)
  add_record(&registry, &capacity, &count, r1);
  add_record(&registry, &capacity, &count, r2);
  add_record(&registry, &capacity, &count, r3);

  // Test bitwise filters
  print_matching_records(registry, count, FLAG_ACTIVE);
  print_matching_records(registry, count, FLAG_VIP);

  // Test toggle_flag
  toggle_flag(&registry[0], FLAG_VIP, 0);
  printf("After removing VIP flag from Alice:\n");
  print_matching_records(registry, count, FLAG_VIP);

  free(registry);
  return 0;
}
