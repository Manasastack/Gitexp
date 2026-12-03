#include <stdio.h>
#include <stdlib.h>


struct Node {
    int data;
    struct Node *left, *right;
};


struct Node* newNode(int data) {
    struct Node* temp = (struct Node*)malloc(sizeof(struct Node));
    temp->data = data;
    temp->left = temp->right = NULL;
    return temp;
}


struct Node* createTree() {
    int n, val;
    printf("Enter number of nodes: ");
    scanf("%d", &n);

    if (n <= 0) return NULL;

    struct Node* queue[100]; 
    int front = 0, rear = 0;

    printf("Enter %d elements in level order: ", n);
    scanf("%d", &val);
    struct Node* root = newNode(val);
    queue[rear++] = root;

    for (int i = 1; i < n; i++) {
        scanf("%d", &val);
        struct Node* temp = newNode(val);
        queue[rear++] = temp;

        
        if (queue[front]->left == NULL) {
            queue[front]->left = temp;
        } else {
            queue[front]->right = temp;
            front++; 
        }
    }
    printf("Tree created!\n");
    return root;
}


void preorder(struct Node* root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}


void inorder(struct Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}


void postorder(struct Node* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}


int main() {
    struct Node* root = NULL;
    int choice;

    while (1) {
        printf("\n1. Create Binary Tree\n");
        printf("2. Preorder Traversal\n");
        printf("3. Inorder Traversal\n");
        printf("4. Postorder Traversal\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                root = createTree();
                break;
            case 2:
                printf("Preorder: ");
                preorder(root);
                printf("\n");
                break;
            case 3:
                printf("Inorder: ");
                inorder(root);
                printf("\n");
                break;
            case 4:
                printf("Postorder: ");
                postorder(root);
                printf("\n");
                break;
            case 5:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}

