/* Module 4: unique feature - improvement advisor */
#include "common.h"

int searchStudent(struct Student *list, int regNo)
{
    register int i;
    for (i = 0; i < studentCount(0); i++)
        if (list[i].regNo == regNo) return i;
    return -1;
}

int weakestSubject(struct Student *s)
{
    register int i;
    int low = 0;
    for (i = 1; i < SUBJECTS; i++)
        if (s->marks.score[i] < s->marks.score[low]) low = i;
    return low;
}

int marksToNextGrade(struct Student *s)
{
    int target;
    if (s->marks.grade == 'A') return 0;
    if (s->marks.grade == 'B') target = 90;
    else if (s->marks.grade == 'C') target = 75;
    else target = 60;
    return target * SUBJECTS - s->marks.total;
}

void showAdvice(struct Student *list)
{
    struct Student *s;
    register int i;
    int pos = searchStudent(list,
              readNumber("Register number: ", 1, 999999999));
    if (pos < 0) { printf("Student not found.\n"); return; }
    s = &list[pos];
    displayResult(s);
    printf("\nIMPROVEMENT ADVICE\nWeakest subject: %s\n",
           subjects[weakestSubject(s)]);
    if (s->marks.grade == 'F') {
        for (i = 0; i < SUBJECTS; i++)
            if (s->marks.score[i] < passMark)
                printf("Need %d more marks to pass %s\n",
                       passMark - s->marks.score[i], subjects[i]);
    } else if (s->marks.grade == 'A') {
        printf("Already in the top grade. Keep it up!\n");
    } else {
        printf("Need %d more total marks for the next grade\n",
               marksToNextGrade(s));
    }
}
