# Student Performance Analysis and Management System

A menu-driven C project to store student records, calculate marks and grades, find toppers, create a class report and suggest how a student can improve.

**C Programming Mini Project (U25RCSG01) | Project 1**

## Problem Statement

Keeping student marks by hand is slow and mistakes are easy to make. This program maintains academic records, calculates subject-wise marks, determines grades, identifies class toppers and generates performance reports.

## Features

- Add students with register number, name, department and marks
- Automatic total, average and grade calculation
- Class topper and subject-wise toppers
- Class report with pass count, fail count and class average
- **Unique feature: Improvement Advisor** shows the weakest subject and the marks needed to pass or reach the next grade
- Records are saved to a file and loaded again at the next start
- Rejects duplicate register numbers and invalid marks

## Preview

When you run the program, it opens this menu:

```
=== STUDENT PERFORMANCE SYSTEM ===
1. Add student
2. Display results
3. Find topper
4. Class report
5. Improvement advice
6. Union demo
0. Exit
Choice:
```

### Adding a student

```
Register number: 101
Name: Arun
Department: CSE
ID type (1-Aadhaar ref, 2-College ID): 2
College ID: CSE101
Maths mark: 92
C Prog mark: 95
Physics mark: 90
Saved. Grade: A
```

### Class report (after adding three students)

```
CLASS REPORT
Students : 3
Passed   : 2
Failed   : 1
Average  : 75.44
Report saved to report.txt
```

### Improvement advice

```
103  Rahul (CSE)  College ID: CSE103
Maths: 65  C Prog: 42  Physics: 58
Total: 165  Average: 55.00  Grade: F

IMPROVEMENT ADVICE
Weakest subject: C Prog
Need 8 more marks to pass C Prog
```

## Grading Rule

| Grade | Condition |
|---|---|
| A | Average 90 and above |
| B | Average 75 and above |
| C | Average 60 and above |
| D | Average below 60 |
| F | Less than 50 in any subject |

## Algorithm

1. Start and load saved records from the file.
2. Show the main menu.
3. Read the user's choice.
4. If the choice is 0, stop.
5. Otherwise, run the selected function using `switch`.
6. When a student is added, calculate the grade and save the records.
7. Go back to step 2.

## C Concepts Used

| Concept | Use in this project |
|---|---|
| Arrays | Student list and subject marks |
| Functions | Adding, grading, displaying, searching and reporting |
| Pointers | Passing student records to functions |
| Structures | `Student` and `Marks` |
| Union | Aadhaar reference or college ID, with `idType` as the tag |
| File pointers | Saving and reading records, writing the report |
| `static` | Student count |
| `register` | Loop variables |
| `auto` | Local sum in grade calculation |
| `extern` | Shared pass mark and subject names |

## Files and Team

| Member | Module | File |
|---|---|---|
| Krish (Collaborator) | Records and file handling | `student.c` |
| Sri Harish | Grades and results | `grade.c` |
| Sridarshan | Toppers and report | `report.c` |
| Gokul Anand | Improvement advisor | `improve.c` |

`main.c` contains the main menu and `common.h` contains the shared definitions.

## Run in Dev-C++

1. Download all the `.c` files and `common.h` into one folder.
2. Open Dev-C++ and select **File → New → Project → Console Application**, choose **C Project** and save it in that folder.
3. Remove the default `main.c` tab from the project without saving it over our file.
4. Select **Project → Add to Project** and add all five `.c` files.
5. Select **Execute → Compile & Run**.

## Run with GCC

```
gcc *.c -o spms
./spms
```

On Windows, type `spms` instead of `./spms`.

The program creates `records.txt` when a student is added and `report.txt` when a class report is generated.

## Note

Only the last 4 digits are stored for the Aadhaar reference. Do not enter a full Aadhaar number. The sample names and marks above are test data.
