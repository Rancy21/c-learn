#include <stdio.h>

typedef struct Student {
  char name[50];
  int age;
  float gpa;
} st;

void update_gpa(struct Student* st, float new_gpa) {
  st->gpa = new_gpa;
  return;
}

void print_student_details(struct Student* st) {
  printf("Student\n--------------------------\nName: %s\nAge: %d\nGPA: %f\n",
         st->name, st->age, st->gpa);
}

int main(void) {
  st charle = {.name = "Charle Darwin", .age = 12, .gpa = 3.12};

  printf("Before Update:\n\n");
  print_student_details(&charle);

  update_gpa(&charle, 3.99);

  printf("After Update:\n\n");
  print_student_details(&charle);
  return 0;
}
