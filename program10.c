#include <stdio.h>
#include <string.h>

#define MAX 50

// 1. Employee Structure
struct Employee {
    int emp_no;
    char name[30];
    char designation[30];
    char department[30];
    int active; // 1 = present, 0 = deleted
};

// 2. Simple Primary Index Structure
struct Index {
    int emp_no;
    int pos; // Position in emp[] array
};

struct Employee emp[MAX];
struct Index idx[MAX];
int totalRecords = 0;
int indexCount = 0;

// Binary Search on Index
int findInIndex(int emp_no) {
    int low = 0, high = indexCount - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (idx[mid].emp_no == emp_no)
            return mid;
        else if (idx[mid].emp_no < emp_no)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// 1. Add New Employee
void addEmployee() {
    int emp_no;
    char name[30], desig[30], dept[30];

    if (totalRecords >= MAX) {
        printf("Storage is full!\n");
        return;
    }

    printf("Enter Emp-No: ");
    scanf("%d", &emp_no);

    if (findInIndex(emp_no) != -1) {
        printf("Error: Emp-No %d already exists!\n", emp_no);
        return;
    }

    printf("Enter Name: ");
    scanf(" %[^\n]", name);

    printf("Enter Designation: ");
    scanf(" %[^\n]", desig);

    printf("Enter Department: ");
    scanf(" %[^\n]", dept);

    // Save record in main array
    int pos = totalRecords++;
    emp[pos].emp_no = emp_no;
    strcpy(emp[pos].name, name);
    strcpy(emp[pos].designation, desig);
    strcpy(emp[pos].department, dept);
    emp[pos].active = 1;

    // Insert into Index in sorted order
    int i = indexCount - 1;
    while (i >= 0 && idx[i].emp_no > emp_no) {
        idx[i + 1] = idx[i];
        i--;
    }
    idx[i + 1].emp_no = emp_no;
    idx[i + 1].pos = pos;
    indexCount++;

    printf("Employee added successfully!\n");
}

// 2. Search Employee by Emp-No
void searchEmployee() {
    int emp_no;
    printf("Enter Emp-No to search: ");
    scanf("%d", &emp_no);

    int i = findInIndex(emp_no);
    if (i == -1) {
        printf("Employee record NOT found.\n");
        return;
    }

    int pos = idx[i].pos;
    printf("\n--- Employee Details ---\n");
    printf("Emp-No      : %d\n", emp[pos].emp_no);
    printf("Name        : %s\n", emp[pos].name);
    printf("Designation : %s\n", emp[pos].designation);
    printf("Department  : %s\n", emp[pos].department);
}

// 3. Remove Employee by Emp-No
void removeEmployee() {
    int emp_no;
    printf("Enter Emp-No to remove: ");
    scanf("%d", &emp_no);

    int i = findInIndex(emp_no);
    if (i == -1) {
        printf("Employee record NOT found.\n");
        return;
    }

    int pos = idx[i].pos;
    emp[pos].active = 0;

    // Shift index entries left
    for (int j = i; j < indexCount - 1; j++) {
        idx[j] = idx[j + 1];
    }
    indexCount--;

    printf("Employee %d removed successfully!\n", emp_no);
}

// 4. Display Employees by Department
void displayByDepartment() {
    char dept[30];
    int found = 0;

    printf("Enter Department name: ");
    scanf(" %[^\n]", dept);

    printf("\n--- Employees in %s ---\n", dept);
    for (int i = 0; i < totalRecords; i++) {
        if (emp[i].active == 1 && strcmp(emp[i].department, dept) == 0) {
            printf("Emp-No: %d | Name: %s | Designation: %s\n",
                   emp[i].emp_no, emp[i].name, emp[i].designation);
            found = 1;
        }
    }

    if (!found) {
        printf("No employees found in %s.\n", dept);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n=== EMPLOYEE RECORD SYSTEM ===\n");
        printf("1. Add Employee\n");
        printf("2. Search Employee by Emp-No\n");
        printf("3. Remove Employee by Emp-No\n");
        printf("4. Display Employees by Department\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEmployee();
                break;
            case 2:
                searchEmployee();
                break;
            case 3:
                removeEmployee();
                break;
            case 4:
                displayByDepartment();
                break;
            case 5:
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Please enter 1 to 5.\n");
        }
    }
}

