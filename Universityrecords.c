#include <stdio.h>
#include <string.h>

#define MAX 50

typedef struct {
    char usn[20];
    char name[40];
    int sem;
    char dept[20];
} Student;

Student s[MAX];
int count = 0;

// Helper function to read details and insert at a given position
void insertAt(int pos) {
    if (count >= MAX) {
        printf("Student list is full!\n");
        return;
    }
    // Shift elements to the right to make room
    for (int i = count; i > pos; i--) {
        s[i] = s[i - 1];
    }

    printf("Enter USN: ");
    scanf(" %s", s[pos].usn);
    printf("Enter Name: ");
    scanf(" %[^\n]", s[pos].name);
    printf("Enter Semester (1-8): ");
    scanf("%d", &s[pos].sem);
    printf("Enter Department: ");
    scanf(" %s", s[pos].dept);

    count++;
    printf("Student record added successfully.\n");
}

// (b) View all student records
void displayAll() {
    if (count == 0) {
        printf("No student records found.\n");
        return;
    }
    printf("\n%-15s %-25s %-10s %-15s\n", "USN", "Name", "Semester", "Department");
    printf("-----------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-15s %-25s %-10d %-15s\n", s[i].usn, s[i].name, s[i].sem, s[i].dept);
    }
}

// (c) Display student records for a given semester
void displayBySemester() {
    if (count == 0) {
        printf("List is empty.\n");
        return;
    }
    int targetSem, found = 0;
    printf("Enter Semester to filter (1-8): ");
    scanf("%d", &targetSem);

    printf("\n--- Students in Semester %d ---\n", targetSem);
    for (int i = 0; i < count; i++) {
        if (s[i].sem == targetSem) {
            printf("USN: %s | Name: %s | Dept: %s\n", s[i].usn, s[i].name, s[i].dept);
            found = 1;
        }
    }
    if (!found) {
        printf("No students found in Semester %d.\n", targetSem);
    }
}

// (d) Insert a new student after a given student's name
void insertAfterName() {
    if (count == 0) {
        printf("List is empty. Cannot search for student name.\n");
        return;
    }
    char targetName[40];
    printf("Enter existing student's Name to insert after: ");
    scanf(" %[^\n]", targetName);

    for (int i = 0; i < count; i++) {
        if (strcmp(s[i].name, targetName) == 0) {
            printf("Enter details of new student:\n");
            insertAt(i + 1);
            printf("Inserted '%s' after '%s'.\n", s[i + 1].name, targetName);
            return;
        }
    }
    printf("Student '%s' not found.\n", targetName);
}

// (e) Delete a student record based on USN or Name
void deleteStudent() {
    if (count == 0) {
        printf("List is empty.\n");
        return;
    }
    char key[40];
    printf("Enter USN or Name of student to delete: ");
    scanf(" %[^\n]", key);

    for (int i = 0; i < count; i++) {
        if (strcmp(s[i].usn, key) == 0 || strcmp(s[i].name, key) == 0) {
            printf("Deleted record: %s (%s)\n", s[i].name, s[i].usn);
            // Shift elements to the left to overwrite deleted record
            for (int j = i; j < count - 1; j++) {
                s[j] = s[j + 1];
            }
            count--;
            return;
        }
    }
    printf("Record matching '%s' not found.\n", key);
}

int main() {
    int choice, n;

    do {
        printf("\n=== University Student Record System ===\n");
        printf("1. Create list (Insert N students)\n");
        printf("2. View all student records\n");
        printf("3. Display records by Semester\n");
        printf("4. Insert new student after a given Name\n");
        printf("5. Delete student record (by USN or Name)\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("How many students to add? ");
                scanf("%d", &n);
                for (int i = 0; i < n; i++) {
                    printf("\nStudent %d:\n", i + 1);
                    insertAt(count);
                }
                break;
            case 2:
                displayAll();
                break;
            case 3:
                displayBySemester();
                break;
            case 4:
                insertAfterName();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 6);

    return 0;
}

