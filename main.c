// Student Results Management System
// Stores student records in memory and computes grades (30% CAT + 70% exam).

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define PASS_MARK 40

/* Data stored for each student */
struct Student {
    char admissionNumber[30];
    char name[100];
    char course[100];
    float catMark;
    float examMark;
    float finalMark;
    char grade;
    int passed;
};

/* Functions */
void displayMenu(void);
void clearInputBuffer(void);
int isNumeric(const char *str);
int readInt(int *value);
int readFloat(float *value);
int readText(char *buffer, int size);
void addStudent(struct Student students[], int *studentCount);
void calculateResult(struct Student *student);
void calculateAllResults(struct Student students[], int studentCount);
int findStudentIndex(struct Student students[], int studentCount, const char *admissionNumber);
void searchStudent(struct Student students[], int studentCount, const char *admissionNumber);
void updateStudent(struct Student students[], int studentCount, const char *admissionNumber);
void displayAllStudents(struct Student students[], int studentCount);
void displayHighestPerformingStudent(struct Student students[], int studentCount);
void displayLowestPerformingStudent(struct Student students[], int studentCount);
float calculateClassAverage(struct Student students[], int studentCount);
int countPassedStudents(struct Student students[], int studentCount);
int countFailedStudents(struct Student students[], int studentCount);
void displayTableHeader(void);
void displayStudentRow(const struct Student *student);

/* Entry point: repeatedly shows the menu and dispatches the user's choice */
int main(void) {
    struct Student students[MAX_STUDENTS];
    int studentCount = 0;
    int choice;

    do {
        displayMenu();
        if (!readInt(&choice)) {
            if (feof(stdin)) {
                printf("Exiting program. Goodbye!\n");
                break;
            }
            choice = -1;
        }

        switch (choice) {
            case 1:
                addStudent(students, &studentCount);
                break;
            case 2:
                calculateAllResults(students, studentCount);
                printf("All student results processed successfully.\n");
                break;
            case 3: {
                char admissionNumber[30];
                printf("Enter admission number: ");
                if (!readText(admissionNumber, sizeof(admissionNumber))) {
                    printf("Invalid admission number.\n");
                } else {
                    searchStudent(students, studentCount, admissionNumber);
                }
                break;
            }
            case 4: {
                char admissionNumber[30];
                printf("Enter admission number: ");
                if (!readText(admissionNumber, sizeof(admissionNumber))) {
                    printf("Invalid admission number.\n");
                } else {
                    updateStudent(students, studentCount, admissionNumber);
                }
                break;
            }
            case 5:
                displayAllStudents(students, studentCount);
                break;
            case 6:
                displayHighestPerformingStudent(students, studentCount);
                break;
            case 7:
                displayLowestPerformingStudent(students, studentCount);
                break;
            case 8:
                printf("Class Average: %.2f\n", calculateClassAverage(students, studentCount));
                break;
            case 9:
                printf("Number of Students Passed: %d\n", countPassedStudents(students, studentCount));
                break;
            case 10:
                printf("Number of Students Failed: %d\n", countFailedStudents(students, studentCount));
                break;
            case 0:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid menu option. Please enter a number between 0 and 10.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

/* Displays the main menu options to the user */
void displayMenu(void) {
    printf("\n");
    printf("=============================================\n");
    printf("    JKUAT STUDENT RESULTS MANAGEMENT SYSTEM\n");
    printf("=============================================\n");
    printf("\n");
    printf("1. Register Student\n");
    printf("2. Process Results\n");
    printf("3. Search Student\n");
    printf("4. Update Student Marks\n");
    printf("5. Display All Student Records\n");
    printf("6. Display Highest Performing Student\n");
    printf("7. Display Lowest Performing Student\n");
    printf("8. Display Class Average\n");
    printf("9. Count Students Who Passed\n");
    printf("10. Count Students Who Failed\n");
    printf("0. Exit\n");
    printf("\n");
    printf("=============================================\n");
    printf("Enter your choice: ");
}

/* Clears any extra characters left in the input buffer */
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard input */
    }
}

/* Checks that a string contains only digits and at most one decimal point */
int isNumeric(const char *str) {
    int i;
    int dotSeen = 0;
    if (str == NULL || str[0] == '\0') {
        return 0;
    }
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            continue;
        }
        if (str[i] == '.' && dotSeen == 0) {
            dotSeen = 1;
            continue;
        }
        return 0;
    }
    return 1;
}

/* Reads and validates an integer from input; returns 1 on success, 0 on failure */
int readInt(int *value) {
    char buffer[20];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        clearInputBuffer();
        return 0;
    }
    int len = (int)strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        clearInputBuffer();
        return 0;
    }
    if (!isNumeric(buffer)) {
        return 0;
    }
    *value = atoi(buffer);
    return 1;
}

/* Reads and validates a float from input; returns 1 on success, 0 on failure */
int readFloat(float *value) {
    char buffer[20];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        clearInputBuffer();
        return 0;
    }
    int len = (int)strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        clearInputBuffer();
        return 0;
    }
    if (!isNumeric(buffer)) {
        return 0;
    }
    *value = atof(buffer);
    return 1;
}

/* Reads a line of text; returns 1 if a non-empty line was read, 0 otherwise */
int readText(char *buffer, int size) {
    int len;
    if (fgets(buffer, size, stdin) == NULL) {
        clearInputBuffer();
        return 0;
    }
    len = (int)strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        clearInputBuffer();
    }
    return buffer[0] != '\0';
}

/* Reads and validates the details, then appends a new student record */
void addStudent(struct Student students[], int *studentCount) {
    char admissionNumber[30];
    float catMark = 0;
    float examMark = 0;
    int i;
    char nameBuffer[100];
    char courseBuffer[100];

    if (*studentCount >= MAX_STUDENTS) {
        printf("Student record list is full. Cannot add more students.\n");
        return;
    }

    printf("Enter admission number: ");
    if (!readText(admissionNumber, sizeof(admissionNumber))) {
        printf("Invalid admission number.\n");
        return;
    }

    for (i = 0; i < *studentCount; i++) {
        if (strcmp(students[i].admissionNumber, admissionNumber) == 0) {
            printf("A student with admission number %s already exists.\n", admissionNumber);
            return;
        }
    }

    strcpy(students[*studentCount].admissionNumber, admissionNumber);

    printf("Enter student name: ");
    if (fgets(nameBuffer, sizeof(nameBuffer), stdin) == NULL) {
        printf("Failed to read student name.\n");
        return;
    }
    {
        int len = (int)strlen(nameBuffer);
        if (len > 0 && nameBuffer[len - 1] == '\n') {
            nameBuffer[len - 1] = '\0';
        } else {
            clearInputBuffer();
        }
    }
    if (nameBuffer[0] == '\0') {
        printf("Student name cannot be empty.\n");
        return;
    }
    strcpy(students[*studentCount].name, nameBuffer);

    printf("Enter course: ");
    if (fgets(courseBuffer, sizeof(courseBuffer), stdin) == NULL) {
        printf("Failed to read course.\n");
        return;
    }
    {
        int len = (int)strlen(courseBuffer);
        if (len > 0 && courseBuffer[len - 1] == '\n') {
            courseBuffer[len - 1] = '\0';
        } else {
            clearInputBuffer();
        }
    }
    if (courseBuffer[0] == '\0') {
        printf("Course cannot be empty.\n");
        return;
    }
    strcpy(students[*studentCount].course, courseBuffer);

    printf("Enter CAT mark (0-100): ");
    if (!readFloat(&catMark)) {
        printf("Invalid CAT mark.\n");
        return;
    }
    if (catMark < 0 || catMark > 100) {
        printf("Invalid CAT mark. It must be between 0 and 100.\n");
        return;
    }

    printf("Enter examination mark (0-100): ");
    if (!readFloat(&examMark)) {
        printf("Invalid examination mark.\n");
        return;
    }
    if (examMark < 0 || examMark > 100) {
        printf("Invalid examination mark. It must be between 0 and 100.\n");
        return;
    }

    students[*studentCount].catMark = catMark;
    students[*studentCount].examMark = examMark;

    calculateResult(&students[*studentCount]);
    *studentCount = *studentCount + 1;

    printf("Student %s registered successfully.\n", admissionNumber);
}

/* Computes the weighted final mark and assigns the corresponding grade */
void calculateResult(struct Student *student) {
    float finalMark = (student->catMark * 0.30) + (student->examMark * 0.70);

    student->finalMark = finalMark;

    if (finalMark >= 70) {
        student->grade = 'A';
        student->passed = 1;
    } else if (finalMark >= 60) {
        student->grade = 'B';
        student->passed = 1;
    } else if (finalMark >= 50) {
        student->grade = 'C';
        student->passed = 1;
    } else if (finalMark >= PASS_MARK) {
        student->grade = 'D';
        student->passed = 1;
    } else {
        student->grade = 'E';
        student->passed = 0;
    }
}

/* Processes results for every student in the list */
void calculateAllResults(struct Student students[], int studentCount) {
    int i;
    for (i = 0; i < studentCount; i++) {
        calculateResult(&students[i]);
    }
}

/* Returns the index of the matching student, or -1 if not found */
int findStudentIndex(struct Student students[], int studentCount, const char *admissionNumber) {
    int i;
    for (i = 0; i < studentCount; i++) {
        if (strcmp(students[i].admissionNumber, admissionNumber) == 0) {
            return i;
        }
    }
    return -1;
}

/* Finds a student by admission number and displays their record */
void searchStudent(struct Student students[], int studentCount, const char *admissionNumber) {
    int index = findStudentIndex(students, studentCount, admissionNumber);
    if (index == -1) {
        printf("Student with admission number %s was not found.\n", admissionNumber);
        return;
    }
    printf("\n--- Student Record ---\n");
    displayTableHeader();
    displayStudentRow(&students[index]);
}

/* Updates the CAT and exam marks of an existing student */
void updateStudent(struct Student students[], int studentCount, const char *admissionNumber) {
    int index = findStudentIndex(students, studentCount, admissionNumber);
    float catMark;
    float examMark;

    if (index == -1) {
        printf("Student with admission number %s was not found.\n", admissionNumber);
        return;
    }

    printf("Current CAT mark: %.2f\n", students[index].catMark);
    printf("Current Examination mark: %.2f\n", students[index].examMark);

    printf("Enter new CAT mark (0-100): ");
    if (!readFloat(&catMark)) {
        printf("Invalid CAT mark.\n");
        return;
    }
    if (catMark < 0 || catMark > 100) {
        printf("Invalid CAT mark. It must be between 0 and 100.\n");
        return;
    }

    printf("Enter new Examination mark (0-100): ");
    if (!readFloat(&examMark)) {
        printf("Invalid examination mark.\n");
        return;
    }
    if (examMark < 0 || examMark > 100) {
        printf("Invalid examination mark. It must be between 0 and 100.\n");
        return;
    }
    students[index].catMark = catMark;
    students[index].examMark = examMark;

    calculateResult(&students[index]);

    printf("Student %s updated successfully.\n", admissionNumber);
}

/* Prints the column headings for the student records table */
void displayTableHeader(void) {
    printf("%-20s  %-20s  %-20s  %6s  %6s  %6s  %5s  %-6s\n",
           "Adm No", "Name", "Course", "CAT", "Exam", "Final", "Grade", "Status");
    printf("--------------------  --------------------  --------------------  ------  ------  ------  -----  ------\n");
}

/* Prints a single student record as one row of the table */
void displayStudentRow(const struct Student *student) {
    printf("%-20.20s  %-20.20s  %-20.20s  %6.2f  %6.2f  %6.2f  %5c  %-6s\n",
           student->admissionNumber, student->name, student->course,
           student->catMark, student->examMark, student->finalMark,
           student->grade, (student->passed == 1) ? "PASS" : "FAIL");
}

/* Displays every registered student in a table */
void displayAllStudents(struct Student students[], int studentCount) {
    int i;

    if (studentCount <= 0) {
        printf("No student records available. Please register students first.\n");
        return;
    }

    printf("\n");
    displayTableHeader();
    for (i = 0; i < studentCount; i++) {
        displayStudentRow(&students[i]);
    }
    printf("Total Students: %d\n", studentCount);
}

/* Finds and displays the student with the highest final mark */
void displayHighestPerformingStudent(struct Student students[], int studentCount) {
    int highestIndex = -1;
    int i;

    if (studentCount <= 0) {
        printf("No student records available.\n");
        return;
    }
    highestIndex = 0;
    for (i = 1; i < studentCount; i++) {
        if (students[i].finalMark > students[highestIndex].finalMark) {
            highestIndex = i;
        }
    }
    printf("Highest Performing Student:\n");
    displayTableHeader();
    displayStudentRow(&students[highestIndex]);
}

/* Finds and displays the student with the lowest final mark */
void displayLowestPerformingStudent(struct Student students[], int studentCount) {
    int lowestIndex = -1;
    int i;

    if (studentCount <= 0) {
        printf("No student records available.\n");
        return;
    }
    lowestIndex = 0;
    for (i = 1; i < studentCount; i++) {
        if (students[i].finalMark < students[lowestIndex].finalMark) {
            lowestIndex = i;
        }
    }
    printf("Lowest Performing Student:\n");
    displayTableHeader();
    displayStudentRow(&students[lowestIndex]);
}

/* Calculates and returns the average final mark of the class */
float calculateClassAverage(struct Student students[], int studentCount) {
    float sum = 0;
    int i;

    if (studentCount <= 0) {
        return 0;
    }

    for (i = 0; i < studentCount; i++) {
        sum = sum + students[i].finalMark;
    }
    return sum / studentCount;
}

/* Returns the number of students who passed */
int countPassedStudents(struct Student students[], int studentCount) {
    int i;
    int count = 0;

    for (i = 0; i < studentCount; i++) {
        if (students[i].passed == 1) {
            count = count + 1;
        }
    }
    return count;
}

/* Returns the number of students who failed */
int countFailedStudents(struct Student students[], int studentCount) {
    int i;
    int count = 0;

    for (i = 0; i < studentCount; i++) {
        if (students[i].passed == 0) {
            count = count + 1;
        }
    }
    return count;
}
