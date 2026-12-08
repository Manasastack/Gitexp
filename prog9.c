#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 101 
typedef struct Part {
    char partNumber[30];
    char partName[50];
    char modelNumber[30];
    char description[100];
} Part;

typedef struct HashNode {
    Part* part;
    struct HashNode* next;
} HashNode;

// Dual Hash Tables for O(1) lookup by either key
HashNode* partTable[TABLE_SIZE] = {NULL};
HashNode* modelTable[TABLE_SIZE] = {NULL};

// djb2 String Hash Function
unsigned int hash(const char* str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash % TABLE_SIZE;
}

// Helper: Insert a Part pointer into a given hash table using a specific key
void insertIntoTable(HashNode* table[], const char* key, Part* part) {
    unsigned int index = hash(key);
    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
    newNode->part = part;
    newNode->next = table[index];
    table[index] = newNode;
}

// Helper: Search a hash table by Part Number or Model Number
Part* searchInTable(HashNode* table[], const char* key, int isPartNum) {
    unsigned int index = hash(key);
    HashNode* curr = table[index];
    while (curr != NULL) {
        const char* target = isPartNum ? curr->part->partNumber : curr->part->modelNumber;
        if (strcmp(target, key) == 0) {
            return curr->part;
        }
        curr = curr->next;
    }
    return NULL;
}

// Helper: Unlink a specific Part pointer from a given hash table
void unlinkFromTable(HashNode* table[], const char* key, Part* targetPart) {
    unsigned int index = hash(key);
    HashNode* curr = table[index];
    HashNode* prev = NULL;

    while (curr != NULL) {
        if (curr->part == targetPart) {
            if (prev == NULL) {
                table[index] = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

// Helper: Read a clean line of input (handles spaces in descriptions/names)
void readLine(char* buffer, int size) {
    if (fgets(buffer, size, stdin)) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

// Operation (a): Add a new part to the repository
void addPart() {
    Part* newPart = (Part*)malloc(sizeof(Part));

    printf("Enter Part Number: ");
    readLine(newPart->partNumber, sizeof(newPart->partNumber));

    // Prevent duplicate Part Numbers
    if (searchInTable(partTable, newPart->partNumber, 1) != NULL) {
        printf("Error: Part Number '%s' already exists!\n", newPart->partNumber);
        free(newPart);
        return;
    }

    printf("Enter Part Name: ");
    readLine(newPart->partName, sizeof(newPart->partName));

    printf("Enter Model Number: ");
    readLine(newPart->modelNumber, sizeof(newPart->modelNumber));

    printf("Enter Description: ");
    readLine(newPart->description, sizeof(newPart->description));

    // Index the same record in both hash tables
    insertIntoTable(partTable, newPart->partNumber, newPart);
    insertIntoTable(modelTable, newPart->modelNumber, newPart);

    printf("Part '%s' added successfully.\n", newPart->partNumber);
}

// Operation (b): Remove an obsolete part by Part Number or Model Number
void removePart() {
    int choice;
    char key[30];
    Part* target = NULL;

    printf("Remove by: 1. Part Number  2. Model Number\nEnter choice: ");
    scanf("%d", &choice);
    getchar(); // Consume trailing newline

    if (choice == 1) {
        printf("Enter Part Number to remove: ");
        readLine(key, sizeof(key));
        target = searchInTable(partTable, key, 1);
    } else if (choice == 2) {
        printf("Enter Model Number to remove: ");
        readLine(key, sizeof(key));
        target = searchInTable(modelTable, key, 0);
    } else {
        printf("Invalid choice.\n");
        return;
    }

    if (target == NULL) {
        printf("Part not found.\n");
        return;
    }

    // Remove references from BOTH hash tables before freeing the Part
    unlinkFromTable(partTable, target->partNumber, target);
    unlinkFromTable(modelTable, target->modelNumber, target);

    printf("Removed Part [%s - %s] successfully.\n", target->partNumber, target->partName);
    free(target);
}

// Operation (c): Search and display part details by Part Number or Model Number
void searchPart() {
    int choice;
    char key[30];
    Part* found = NULL;

    printf("Search by: 1. Part Number  2. Model Number\nEnter choice: ");
    scanf("%d", &choice);
    getchar(); // Consume trailing newline

    if (choice == 1) {
        printf("Enter Part Number: ");
        readLine(key, sizeof(key));
        found = searchInTable(partTable, key, 1);
    } else if (choice == 2) {
        printf("Enter Model Number: ");
        readLine(key, sizeof(key));
        found = searchInTable(modelTable, key, 0);
    } else {
        printf("Invalid choice.\n");
        return;
    }

    if (found != NULL) {
        printf("\n--- Part Details ---\n");
        printf("Part Number : %s\n", found->partNumber);
        printf("Part Name   : %s\n", found->partName);
        printf("Model Number: %s\n", found->modelNumber);
        printf("Description : %s\n", found->description);
        printf("--------------------\n");
    } else {
        printf("Part not found in repository.\n");
    }
}

// Cleanup all allocated memory on exit
void freeRepository() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* curr = partTable[i];
        while (curr != NULL) {
            HashNode* temp = curr;
            curr = curr->next;
            free(temp->part); // Free actual Part record once
            free(temp);
        }
        HashNode* mCurr = modelTable[i];
        while (mCurr != NULL) {
            HashNode* temp = mCurr;
            mCurr = mCurr->next;
            free(temp);       // Only free wrapper node (Part already freed)
        }
    }
}

int main() {
    int choice;

    do {
        printf("\n=== Machine Parts Repository ===\n");
        printf("1. Add a new part\n");
        printf("2. Remove an obsolete part\n");
        printf("3. Search and display part details\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) break;
        getchar(); // Consume trailing newline

        switch (choice) {
            case 1: addPart(); break;
            case 2: removePart(); break;
            case 3: searchPart(); break;
            case 4:
                freeRepository();
                printf("Exiting repository. Memory cleaned up.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}
 
