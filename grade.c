/* Module 2: grades and result display */
#include "common.h"

void calculateGrade(struct Student *s)
{
    auto int sum = 0;
    int failed = 0;
    register int i;
    for (i = 0; i < SUBJECTS; i++) {
        sum += s->marks.score[i];
        if (s->marks.score[i] < passMark) failed = 1;
    }
    s->marks.total = sum;
    s->marks.average = (float)sum / SUBJECTS;

    if (failed) s->marks.grade = 'F';
    else if (s->marks.average >= 90) s->marks.grade = 'A';
    else if (s->marks.average >= 75) s->marks.grade = 'B';
    else if (s->marks.average >= 60) s->marks.grade = 'C';
    else s->marks.grade = 'D';
}

void displayResult(struct Student *s)
{
    register int i;
    printf("\n%d  %s (%s)  ", s->regNo, s->name, s->dept);
    if (s->idType == 1) printf("Aadhaar ref: %04d\n", s->id.aadhaarRef);
    else printf("College ID: %s\n", s->id.collegeId);
    for (i = 0; i < SUBJECTS; i++)
        printf("%s: %d  ", subjects[i], s->marks.score[i]);
    printf("\nTotal: %d  Average: %.2f  Grade: %c\n",
           s->marks.total, s->marks.average, s->marks.grade);
}

void displayAll(struct Student *list)
{
    register int i;
    if (studentCount(0) == 0) printf("No records.\n");
    for (i = 0; i < studentCount(0); i++)
        displayResult(&list[i]);
}

void idDemo(void)
{
    union ID id;
    id.aadhaarRef = 4321;
    printf("\nAadhaar ref stored  : %d\n", id.aadhaarRef);
    strcpy(id.collegeId, "CSE101");
    printf("College ID stored   : %s\n", id.collegeId);
    printf("Aadhaar ref now     : %d (overwritten)\n", id.aadhaarRef);
    printf("Size of union       : %d bytes (shared)\n", (int)sizeof id);
}
