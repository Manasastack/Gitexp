#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int key;
    char name[50];
    char info[50];
    struct Node *left;
    struct Node *right;
} Node;

Node* createNode(int key, const char* name, const char* info) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = key;
    strcpy(newNode->name, name);
    strcpy(newNode->info, info);
    newNode->left = newNode->right = NULL;
    return newNode;
}

// 1. Insert node into BST
Node* insert(Node* root, int key, const char* name, const char* info) {
    if (root == NULL) {
        printf("Record [%d] inserted successfully.\n", key);
        return createNode(key, name, info);
    }
    if (key < root->key) {
        root->left = insert(root->left, key, name, info);
    } else if (key > root->key) {
        root->right = insert(root->right, key, name, info);
    } else {
        printf("Error: Key %d already exists! Duplicate ignored.\n", key);
    }
    return root;
}

// 2. In-order Traversal (Sorted display)
void inorderTraversal(Node* root) {
    if (root != NULL) {
        inorderTraversal(root->left);
        printf("Key: %-5d | Name: %-18s | Info: %s\n", root->key, root->name, root->info);
        inorderTraversal(root->right);
    }
}

// 3. Hierarchical Visual Display
void displayHierarchy(Node* root, int level) {
    if (root == NULL) return;
    for (int i = 0; i < level; i++) printf("    ");
    printf("|-- [%d] %s (%s)\n", root->key, root->name, root->info);
    displayHierarchy(root->left, level + 1);
    displayHierarchy(root->right, level + 1);
}

// 4. Quick Search by Key
Node* search(Node* root, int key) {
    if (root == NULL || root->key == key) {
        return root;
    }
    if (key < root->key) {
        return search(root->left, key);
    }
    return search(root->right, key);
}

// Free memory on exit
void freeTree(Node* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    Node* root = NULL;
    int choice, key;
    char name[50], info[50];

    while (1) {
        printf("\n=== Hierarchical Data Manager (BST) ===\n");
        printf("1. Insert Information\n");
        printf("2. Traversal (Display All Sorted)\n");
        printf("3. Display Hierarchy Structure\n");
        printf("4. Quick Search by Key\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter Numeric Key: ");
                scanf("%d", &key);
                printf("Enter Name/Title: ");
                scanf(" %49[^\n]", name);
                printf("Enter Description/Role: ");
                scanf(" %49[^\n]", info);
                root = insert(root, key, name, info);
                break;

            case 2:
                if (root == NULL) {
                    printf("Tree is empty.\n");
                } else {
                    printf("\n--- All Records (In-Order Traversal) ---\n");
                    inorderTraversal(root);
                }
                break;

            case 3:
                if (root == NULL) {
                    printf("Tree is empty.\n");
                } else {
                    printf("\n--- Tree Hierarchy ---\n");
                    displayHierarchy(root, 0);
                }
                break;

            case 4:
                printf("Enter Key to search: ");
                scanf("%d", &key);
                Node* res = search(root, key);
                if (res != NULL) {
                    printf("FOUND -> Key: %d | Name: %s | Info: %s\n", res->key, res->name, res->info);
                } else {
                    printf("Key %d NOT FOUND.\n", key);
                }
                break;

            case 5:
                freeTree(root);
                printf("Memory freed. Exiting.\n");
                return 0;

            default:
                printf("Invalid choice! Please select 1-5.\n");
        }
    }

    freeTree(root);
    return 0;
}

