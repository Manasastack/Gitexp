#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student {
    char usn[20];
    char name[40];
    int sem;
    char dept[20];
    struct Student *next;
} Student;

Student *head = NULL;

// Helper function to create a new student node
Student* createNode() {
    Student *newNode = (Student*)malloc(sizeof(Student));
    printf("Enter USN: ");
    scanf(" %s", newNode->usn);
    printf("Enter Name: ");
    scanf(" %[^\n]", newNode->name);
    printf("Enter Semester (1-8): ");
    scanf("%d", &newNode->sem);
    printf("Enter Department: ");
    scanf(" %s", newNode->dept);
    newNode->next = NULL;
    return newNode;
}

// (a) Create list / Insert student at the end
void insertEnd() {
    Student *newNode = createNode();
    if (head == NULL) {
        head = newNode;
    } else {
        Student *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    printf("Student record added successfully.\n");
}

// (b) View all student records
void displayAll() {
    if (head == NULL) {
        printf("No student records found.\n");
        return;
    }
    printf("\n%-15s %-25s %-10s %-15s\n", "USN", "Name", "Semester", "Department");
    printf("-----------------------------------------------------------------\n");
    for (Student *temp = head; temp != NULL; temp = temp->next) {
        printf("%-15s %-25s %-10d %-15s\n", temp->usn, temp->name, temp->sem, temp->dept);
    }
}

// (c) Display student records for a given semester
void displayBySemester() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    int targetSem, found = 0;
    printf("Enter Semester to filter (1-8): ");
    scanf("%d", &targetSem);

    printf("\n--- Students in Semester %d ---\n", targetSem);
    for (Student *temp = head; temp != NULL; temp = temp->next) {
        if (temp->sem == targetSem) {
            printf("USN: %s | Name: %s | Dept: %s\n", temp->usn, temp->name, temp->dept);
            found = 1;
        }
    }
    if (!found) {
        printf("No students found in Semester %d.\n", targetSem);
    }
}

// (d) Insert a new student after a given student's name
void insertAfterName() {
    if (head == NULL) {
        printf("List is empty. Cannot search for student name.\n");
        return;
    }
    char targetName[40];
    printf("Enter existing student's Name to insert after: ");
    scanf(" %[^\n]", targetName);

    Student *temp = head;
    while (temp != NULL && strcmp(temp->name, targetName) != 0) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Student '%s' not found.\n", targetName);
    } else {
        printf("Enter details of new student:\n");
        Student *newNode = createNode();
        newNode->next = temp->next;
        temp->next = newNode;
        printf("Inserted '%s' after '%s'.\n", newNode->name, targetName);
    }
}

// (e) Delete a student record based on USN or Name
void deleteStudent() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    char key[40];
    printf("Enter USN or Name of student to delete: ");
    scanf(" %[^\n]", key);

    Student *temp = head, *prev = NULL;
    while (temp != NULL && strcmp(temp->usn, key) != 0 && strcmp(temp->name, key) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Record matching '%s' not found.\n", key);
        return;
    }

    if (prev == NULL) {
        head = temp->next; // Deleting the first node
    } else {
        prev->next = temp->next;
    }
    printf("Deleted record: %s (%s)\n", temp->name, temp->usn);
    free(temp);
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
                    insertEnd();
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

