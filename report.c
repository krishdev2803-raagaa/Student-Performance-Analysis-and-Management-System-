/* Module 3: toppers and class report */
#include "common.h"

int findTopper(struct Student *list)
{
    register int i;
    int best = 0;
    if (studentCount(0) == 0) return -1;
    for (i = 1; i < studentCount(0); i++)
        if (list[i].marks.total > list[best].marks.total) best = i;
    return best;
}

void subjectToppers(struct Student *list)
{
    register int i, j;
    printf("\nSUBJECT TOPPERS\n");
    for (j = 0; j < SUBJECTS; j++) {
        int best = 0;
        for (i = 1; i < studentCount(0); i++)
            if (list[i].marks.score[j] > list[best].marks.score[j]) best = i;
        printf("%-8s: %s (%d)\n", subjects[j], list[best].name,
               list[best].marks.score[j]);
    }
}

float classAverage(struct Student *list)
{
    register int i;
    float sum = 0;
    if (studentCount(0) == 0) return 0;
    for (i = 0; i < studentCount(0); i++)
        sum += list[i].marks.average;
    return sum / studentCount(0);
}

void generateReport(struct Student *list)
{
    FILE *fp;
    register int i;
    int pass = 0, n = studentCount(0);
    if (n == 0) { printf("No records.\n"); return; }
    for (i = 0; i < n; i++)
        if (list[i].marks.grade != 'F') pass++;

    printf("\nCLASS REPORT\nStudents : %d\nPassed   : %d\n", n, pass);
    printf("Failed   : %d\nAverage  : %.2f\n", n - pass, classAverage(list));

    fp = fopen("report.txt", "w");
    if (fp == NULL) { printf("Cannot write report.\n"); return; }
    fprintf(fp, "Students %d\nPassed %d\nFailed %d\nAverage %.2f\n",
            n, pass, n - pass, classAverage(list));
    fclose(fp);
    printf("Report saved to report.txt\n");
}
