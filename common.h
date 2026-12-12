#ifndef COMMON_H
#define COMMON_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 50
#define SUBJECTS 3

/* Only one member is used at a time (idType tells which) */
union ID {
    int aadhaarRef;          /* reference number, not the full Aadhaar */
    char collegeId[12];
};
struct Marks {
    int score[SUBJECTS];
    int total;
    float average;
    char grade;
};
struct Student {
    int regNo;
    char name[30];
    char dept[10];
    int idType;              /* 1 = Aadhaar reference, 2 = college ID */
    union ID id;
    struct Marks marks;
};

extern int passMark;         /* defined in main.c */
extern const char *subjects[SUBJECTS];

/* Module 1 */
int studentCount(int change);
int readNumber(const char *msg, int low, int high);
void readText(const char *msg, char *text, int size);
void addStudent(struct Student *list);
void saveRecords(struct Student *list);
void loadRecords(struct Student *list);
/* Module 2 */
void calculateGrade(struct Student *s);
void displayResult(struct Student *s);
void displayAll(struct Student *list);
void idDemo(void);
/* Module 3 */
int findTopper(struct Student *list);
void subjectToppers(struct Student *list);
float classAverage(struct Student *list);
void generateReport(struct Student *list);
/* Module 4 */
int searchStudent(struct Student *list, int regNo);
int weakestSubject(struct Student *s);
int marksToNextGrade(struct Student *s);
void showAdvice(struct Student *list);
#endif
