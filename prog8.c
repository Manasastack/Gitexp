#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for a Student Node
struct Student {
    char usn[20];
    char name[50];
    int sem;
    char dept[20];
    struct Student *next;
};

struct Student *head = NULL;

// Helper function to create a new student node
struct Student* createNode() {
    struct Student *newNode = (struct Student*)malloc(sizeof(struct Student));
    printf("Enter USN: ");
    scanf("%s", newNode->usn);
    printf("Enter Name (no spaces, e.g., Rahul_K): ");
    scanf("%s", newNode->name);
    printf("Enter Semester (1-8): ");
    scanf("%d", &newNode->sem);
    printf("Enter Department: ");
    scanf("%s", newNode->dept);
    newNode->next = NULL;
    return newNode;
}

// a. Create list of student records (Insert at End)
void createList() {
    int n;
    printf("Enter number of students to add: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\n--- Student %d ---\n", i + 1);
        struct Student *newNode = createNode();

        if (head == NULL) {
            head = newNode;
        } else {
            struct Student *temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    printf("\nRecords added successfully!\n");
}

// b. View all student records
void viewAll() {
    if (head == NULL) {
        printf("\nNo student records found!\n");
        return;
    }

    struct Student *temp = head;
    printf("\n%-15s %-20s %-10s %-10s\n", "USN", "Name", "Semester", "Department");
    printf("----------------------------------------------------------\n");
    while (temp != NULL) {
        printf("%-15s %-20s %-10d %-10s\n", temp->usn, temp->name, temp->sem, temp->dept);
        temp = temp->next;
    }
}

// c. Display student records for a given semester
void displayBySem() {
    if (head == NULL) {
        printf("\nNo student records found!\n");
        return;
    }

    int targetSem, found = 0;
    printf("Enter Semester to search (1-8): ");
    scanf("%d", &targetSem);

    struct Student *temp = head;
    printf("\nStudents in Semester %d:\n", targetSem);
    printf("%-15s %-20s %-10s %-10s\n", "USN", "Name", "Semester", "Department");
    printf("----------------------------------------------------------\n");
    while (temp != NULL) {
        if (temp->sem == targetSem) {
            printf("%-15s %-20s %-10d %-10s\n", temp->usn, temp->name, temp->sem, temp->dept);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found) {
        printf("No students found in Semester %d.\n", targetSem);
    }
}

// d. Insert a new student after a given student's name
void insertAfterName() {
    if (head == NULL) {
        printf("\nList is empty! Create a list first.\n");
        return;
    }

    char targetName[50];
    printf("Enter the student's Name after whom to insert: ");
    scanf("%s", targetName);

    struct Student *temp = head;
    while (temp != NULL && strcmp(temp->name, targetName) != 0) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Student '%s' not found!\n", targetName);
    } else {
        printf("\nEnter details of the new student:\n");
        struct Student *newNode = createNode();
        newNode->next = temp->next;
        temp->next = newNode;
        printf("Student inserted after %s!\n", targetName);
    }
}

// e. Delete a student record (based on USN or Name)
void deleteRecord() {
    if (head == NULL) {
        printf("\nList is empty! Nothing to delete.\n");
        return;
    }

    char key[50];
    printf("Enter USN or Name of student to delete: ");
    scanf("%s", key);

    struct Student *temp = head, *prev = NULL;

    while (temp != NULL && strcmp(temp->usn, key) != 0 && strcmp(temp->name, key) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Student record '%s' not found!\n", key);
        return;
    }

    // If node to be deleted is head
    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);
    printf("Student record '%s' deleted successfully!\n", key);
}

// Menu-driven main function
int main() {
    int choice;

    while (1) {
        printf("\n=== UNIVERSITY STUDENT RECORD SYSTEM ===\n");
        printf("1. Create Student List (Insert at End)\n");
        printf("2. View All Student Records\n");
        printf("3. Display Records by Semester\n");
        printf("4. Insert Student After Given Name\n");
        printf("5. Delete Student Record (by USN or Name)\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createList(); break;
            case 2: viewAll(); break;
            case 3: displayBySem(); break;
            case 4: insertAfterName(); break;
            case 5: deleteRecord(); break;
            case 6: printf("Exiting...\n"); return 0;
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

