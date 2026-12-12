#include "common.h"

int passMark = 50;
const char *subjects[SUBJECTS] = {"Maths", "C Prog", "Physics"};

int main(void)
{
    struct Student list[MAX];
    int choice, t;

    loadRecords(list);
    do {
        printf("\n=== STUDENT PERFORMANCE SYSTEM ===\n");
        printf("1. Add student\n2. Display results\n3. Find topper\n");
        printf("4. Class report\n5. Improvement advice\n");
        printf("6. Union demo\n0. Exit\n");
        choice = readNumber("Choice: ", 0, 6);

        switch (choice) {
        case 1: addStudent(list); break;
        case 2: displayAll(list); break;
        case 3:
            t = findTopper(list);
            if (t < 0) printf("No records.\n");
            else { printf("\nCLASS TOPPER\n"); displayResult(&list[t]);
                   subjectToppers(list); }
            break;
        case 4: generateReport(list); break;
        case 5: showAdvice(list); break;
        case 6: idDemo(); break;
        }
    } while (choice != 0);
    return 0;
}
