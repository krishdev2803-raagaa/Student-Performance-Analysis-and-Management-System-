/* Module 1: student records and file storage */
#include "common.h"

int studentCount(int change)
{
    static int count = 0;    /* keeps its value between calls */
    count = count + change;
    return count;
}

int readNumber(const char *msg, int low, int high)
{
    char line[50];
    int n;
    while (1) {
        printf("%s", msg);
        if (fgets(line, sizeof line, stdin) == NULL) exit(0);
        if (sscanf(line, "%d", &n) == 1 && n >= low && n <= high)
            return n;
        printf("Enter a number from %d to %d.\n", low, high);
    }
}

void readText(const char *msg, char *text, int size)
{
    char line[100];
    register int i;
    do {
        printf("%s", msg);
        if (fgets(line, sizeof line, stdin) == NULL) exit(0);
        line[strcspn(line, "\n")] = '\0';
    } while (line[0] == '\0');
    for (i = 0; line[i] != '\0'; i++)
        if (line[i] == ',') line[i] = ' ';   /* comma separates fields */
    strncpy(text, line, size - 1);
    text[size - 1] = '\0';
}

void addStudent(struct Student *list)
{
    struct Student *s;
    register int i;
    int n = studentCount(0);

    if (n == MAX) { printf("List is full.\n"); return; }
    s = &list[n];
    s->regNo = readNumber("Register number: ", 1, 999999999);
    if (searchStudent(list, s->regNo) >= 0) {
        printf("Register number already exists.\n");
        return;
    }
    readText("Name: ", s->name, sizeof s->name);
    readText("Department: ", s->dept, sizeof s->dept);
    s->idType = readNumber("ID type (1-Aadhaar ref, 2-College ID): ", 1, 2);
    if (s->idType == 1)
        s->id.aadhaarRef = readNumber("Aadhaar ref (last 4 digits): ", 0, 9999);
    else
        readText("College ID: ", s->id.collegeId, sizeof s->id.collegeId);
    for (i = 0; i < SUBJECTS; i++) {
        printf("%s ", subjects[i]);
        s->marks.score[i] = readNumber("mark: ", 0, 100);
    }
    calculateGrade(s);
    studentCount(1);
    saveRecords(list);
    printf("Saved. Grade: %c\n", s->marks.grade);
}

void saveRecords(struct Student *list)
{
    FILE *fp = fopen("records.txt", "w");
    register int i;
    if (fp == NULL) { printf("Cannot save file.\n"); return; }
    for (i = 0; i < studentCount(0); i++) {
        struct Student *s = &list[i];
        fprintf(fp, "%d,%s,%s,%d,", s->regNo, s->name, s->dept, s->idType);
        if (s->idType == 1) fprintf(fp, "%d,", s->id.aadhaarRef);
        else fprintf(fp, "%s,", s->id.collegeId);
        fprintf(fp, "%d,%d,%d\n", s->marks.score[0],
                s->marks.score[1], s->marks.score[2]);
    }
    fclose(fp);
}

void loadRecords(struct Student *list)
{
    FILE *fp = fopen("records.txt", "r");
    struct Student s;
    char idText[12];
    if (fp == NULL) return;          /* first run: no file yet */
    while (studentCount(0) < MAX &&
           fscanf(fp, " %d,%29[^,],%9[^,],%d,%11[^,],%d,%d,%d",
                  &s.regNo, s.name, s.dept, &s.idType, idText,
                  &s.marks.score[0], &s.marks.score[1],
                  &s.marks.score[2]) == 8) {
        if (s.idType == 1) s.id.aadhaarRef = atoi(idText);
        else strcpy(s.id.collegeId, idText);
        calculateGrade(&s);
        list[studentCount(0)] = s;
        studentCount(1);
    }
    fclose(fp);
}
