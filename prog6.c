#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEUE 100

// Structure for a Binary Tree Node
typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

// Structure for a Queue (used for level-order insertion)
typedef struct {
    Node *items[MAX_QUEUE];
    int front;
    int rear;
} Queue;

// Queue helper functions
void initQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isQueueEmpty(Queue *q) {
    return q->front == -1 || q->front > q->rear;
}

void enqueue(Queue *q, Node *node) {
    if (q->rear == MAX_QUEUE - 1) {
        printf("Queue overflow!\n");
        return;
    }
    if (q->front == -1) {
        q->front = 0;
    }
    q->items[++(q->rear)] = node;
}

Node *dequeue(Queue *q) {
    if (isQueueEmpty(q)) {
        return NULL;
    }
    return q->items[(q->front)++];
}

Node *peekQueue(Queue *q) {
    if (isQueueEmpty(q)) {
        return NULL;
    }
    return q->items[q->front];
}

// Helper function to allocate a new tree node
Node *createNode(int key) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = key;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Free existing tree memory before creating a new tree
void freeTree(Node *root) {
    if (root == NULL) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

// a & b(i). Create a Binary Tree by inserting keys in level order
Node *createTree() {
    int n, key;
    printf("Enter the number of nodes to insert: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of nodes.\n");
        return NULL;
    }

    Queue q;
    initQueue(&q);
    Node *root = NULL;

    printf("Enter %d integer keys in level order:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &key);
        Node *newNode = createNode(key);

        if (root == NULL) {
            root = newNode;
        } else {
            Node *parent = peekQueue(&q);
            if (parent->left == NULL) {
                parent->left = newNode;
            } else if (parent->right == NULL) {
                parent->right = newNode;
                dequeue(&q); // Parent now has both children; remove from queue
            }
        }
        enqueue(&q, newNode);
    }

    printf("Binary Tree created successfully!\n");
    return root;
}

// b(ii). Preorder Traversal: Root -> Left -> Right
void preorder(Node *root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

// b(iii). Inorder Traversal: Left -> Root -> Right
void inorder(Node *root) {
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

// b(iv). Postorder Traversal: Left -> Right -> Root
void postorder(Node *root) {
    if (root == NULL) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

// c. Menu-driven interface
int main() {
    Node *root = NULL;
    int choice;

    while (1) {
        printf("\n--- Binary Tree Operations Menu ---\n");
        printf("1. Create Binary Tree (Level Order)\n");
        printf("2. Display Preorder Traversal\n");
        printf("3. Display Inorder Traversal\n");
        printf("4. Display Postorder Traversal\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                if (root != NULL) {
                    freeTree(root); // Prevent memory leak if recreating tree
                }
                root = createTree();
                break;

            case 2:
                if (root == NULL) {
                    printf("Tree is empty! Please create the tree first.\n");
                } else {
                    printf("Preorder Traversal: ");
                    preorder(root);
                    printf("\n");
                }
                break;

            case 3:
                if (root == NULL) {
                    printf("Tree is empty! Please create the tree first.\n");
                } else {
                    printf("Inorder Traversal: ");
                    inorder(root);
                    printf("\n");
                }
                break;

            case 4:
                if (root == NULL) {
                    printf("Tree is empty! Please create the tree first.\n");
                } else {
                    printf("Postorder Traversal: ");
                    postorder(root);
                    printf("\n");
                }
                break;

            case 5:
                freeTree(root);
                printf("Exiting program. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Please select between 1 and 5.\n");
        }
    }

    return 0;
}

