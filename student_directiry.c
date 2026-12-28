#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX 100

struct StudentInfo {
    int rollNo;
    char fullName[50];
    char branch[20];
    char section;
};

struct StudentInfo s[MAX];
int count = 0;

// Remove extra spaces
void trim(char str[]) {
    int i = 0, j = strlen(str) - 1;

    while (isspace((unsigned char)str[i]))
        i++;

    while (j >= i && isspace((unsigned char)str[j]))
        j--;

    str[j + 1] = '\0';

    if (i > 0)
        memmove(str, str + i, j - i + 2);
}

// Compare strings ignoring case
int equalIgnoreCase(char a[], char b[]) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

// Check substring ignoring case
int containsIgnoreCase(char str[], char sub[]) {
    int i, j;

    for (i = 0; str[i]; i++) {
        for (j = 0; sub[j] &&
             tolower((unsigned char)str[i+j]) ==
             tolower((unsigned char)sub[j]); j++);

        if (sub[j] == '\0')
            return 1;
    }
    return 0;
}

// Add student
void addStudent() {
    if (count == MAX) {
        printf("Directory is full!\n");
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &s[count].rollNo);
    getchar();

    printf("Enter Full Name: ");
    fgets(s[count].fullName, 50, stdin);
    s[count].fullName[strcspn(s[count].fullName, "\n")] = '\0';
    trim(s[count].fullName);

    printf("Enter Branch: ");
    fgets(s[count].branch, 20, stdin);
    s[count].branch[strcspn(s[count].branch, "\n")] = '\0';
    trim(s[count].branch);

    printf("Enter Section: ");
    scanf(" %c", &s[count].section);

    count++;
    printf("Student added successfully!\n");
}

// Display students
void viewStudents() {
    int i;

    if (count == 0) {
        printf("No student records available.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        printf("\nRoll Number: %d", s[i].rollNo);
        printf("\nName: %s", s[i].fullName);
        printf("\nBranch: %s", s[i].branch);
        printf("\nSection: %c\n", s[i].section);
    }
}

// Update student
void updateStudent() {
    int roll, i;

    printf("Enter Roll Number to update: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (s[i].rollNo == roll) {
            getchar();

            printf("Enter New Name: ");
            fgets(s[i].fullName, 50, stdin);
            s[i].fullName[strcspn(s[i].fullName, "\n")] = '\0';
            trim(s[i].fullName);

            printf("Enter New Branch: ");
            fgets(s[i].branch, 20, stdin);
            s[i].branch[strcspn(s[i].branch, "\n")] = '\0';
            trim(s[i].branch);

            printf("Enter New Section: ");
            scanf(" %c", &s[i].section);

            printf("Record updated successfully!\n");
            return;
        }
    }

    printf("Student not found!\n");
}

// Search student
void searchStudent() {
    int choice, roll, i, found = 0;
    char name[50];

    printf("\n1. Search by Roll Number");
    printf("\n2. Search by Name");
    printf("\nEnter choice: ");
    scanf("%d", &choice);
    getchar();

    if (choice == 1) {
        printf("Enter Roll Number: ");
        scanf("%d", &roll);

        for (i = 0; i < count; i++) {
            if (s[i].rollNo == roll) {
                printf("\nName: %s", s[i].fullName);
                printf("\nBranch: %s", s[i].branch);
                printf("\nSection: %c\n", s[i].section);
                found = 1;
            }
        }
    }
    else if (choice == 2) {
        printf("Enter Full or Partial Name: ");
        fgets(name, 50, stdin);
        name[strcspn(name, "\n")] = '\0';
        trim(name);

        if (strlen(name) == 0) {
            printf("Search name cannot be empty!\n");
            return;
        }

        for (i = 0; i < count; i++) {
            if (containsIgnoreCase(s[i].fullName, name)) {
                printf("\nRoll Number: %d", s[i].rollNo);
                printf("\nName: %s", s[i].fullName);
                printf("\nBranch: %s", s[i].branch);
                printf("\nSection: %c\n", s[i].section);
                found = 1;
            }
        }
    }
    else {
        printf("Invalid choice!\n");
        return;
    }

    if (!found)
        printf("No matching records found!\n");
}

// Filter students
void filterStudents() {
    char branch[20];
    char section;
    int i, found = 0;

    getchar();

    printf("Enter Branch: ");
    fgets(branch, 20, stdin);
    branch[strcspn(branch, "\n")] = '\0';
    trim(branch);

    printf("Enter Section: ");
    scanf(" %c", &section);

    for (i = 0; i < count; i++) {
        if (equalIgnoreCase(s[i].branch, branch) &&
            toupper((unsigned char)s[i].section) ==
            toupper((unsigned char)section)) {

            printf("\nRoll Number: %d", s[i].rollNo);
            printf("\nName: %s", s[i].fullName);
            printf("\nBranch: %s", s[i].branch);
            printf("\nSection: %c\n", s[i].section);
            found = 1;
        }
    }

    if (!found)
        printf("No matching students found!\n");
}

// Main function
int main() {
    int choice;

    do {
        printf("\n\n--- STUDENT DIRECTORY ---");
        printf("\n1. Add Student");
        printf("\n2. View Students");
        printf("\n3. Update Student");
        printf("\n4. Search Student");
        printf("\n5. Filter by Branch and Section");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: updateStudent(); break;
            case 4: searchStudent(); break;
            case 5: filterStudents(); break;
            case 6: printf("Exiting program...\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}
