#include <stdio.h>
#include <string.h>

#define MAX 20

char cities[MAX][30];
int adj[MAX][MAX];
int n = 0; // Number of cities

// Helper: Find index of a city by name (returns -1 if not found)
int getCityIndex(char name[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(cities[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

// a. Create Graph of N cities and interconnecting roads
void createGraph() {
    int roads, u, v;
    char city1[30], city2[30];

    printf("Enter number of cities (max %d): ", MAX);
    scanf("%d", &n);

    // Initialize adjacency matrix to 0
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            adj[i][j] = 0;
        }
    }

    // Read city names
    for (int i = 0; i < n; i++) {
        printf("Enter name of City %d: ", i + 1);
        scanf(" %[^\n]", cities[i]);
    }

    printf("Enter number of interconnecting roads: ");
    scanf("%d", &roads);

    // Read road connections
    for (int i = 0; i < roads; i++) {
        printf("Road %d - Enter Source City: ", i + 1);
        scanf(" %[^\n]", city1);
        printf("Road %d - Enter Destination City: ", i + 1);
        scanf(" %[^\n]", city2);

        u = getCityIndex(city1);
        v = getCityIndex(city2);

        if (u != -1 && v != -1) {
            adj[u][v] = 1;
            adj[v][u] = 1; // Two-way road (undirected graph)
        } else {
            printf("Invalid city name! Please re-enter this road.\n");
            i--;
        }
    }
    printf("City road network created successfully!\n");
}

// b. Display Graph Representation (Adjacency Matrix & Connections)
void displayGraph() {
    if (n == 0) {
        printf("Graph is empty! Create the graph first.\n");
        return;
    }

    printf("\n--- Adjacency Matrix ---\n      ");
    for (int i = 0; i < n; i++) {
        printf("%-10s ", cities[i]);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%-10s ", cities[i]);
        for (int j = 0; j < n; j++) {
            printf("%-10d ", adj[i][j]);
        }
        printf("\n");
    }

    printf("\n--- Direct Road Connections ---\n");
    for (int i = 0; i < n; i++) {
        printf("%s -> ", cities[i]);
        int hasRoad = 0;
        for (int j = 0; j < n; j++) {
            if (adj[i][j] == 1) {
                printf("%s  ", cities[j]);
                hasRoad = 1;
            }
        }
        if (!hasRoad) printf("No direct roads");
        printf("\n");
    }
}

// Helper: Breadth-First Search (BFS) from start city
void bfs(int start, int visited[]) {
    int queue[MAX], front = 0, rear = 0;

    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int curr = queue[front++];
        for (int i = 0; i < n; i++) {
            if (adj[curr][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

// c. Print all cities reachable by road from a given city
void printReachableCities() {
    if (n == 0) {
        printf("Graph is empty! Create the graph first.\n");
        return;
    }

    char startCity[30];
    int visited[MAX];

    printf("Enter starting city name: ");
    scanf(" %[^\n]", startCity);

    int start = getCityIndex(startCity);
    if (start == -1) {
        printf("City '%s' not found!\n", startCity);
        return;
    }

    bfs(start, visited);

    printf("\nCities reachable from %s:\n", startCity);
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (i != start && visited[i] == 1) {
            printf("- %s\n", cities[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No other cities are reachable from %s.\n", startCity);
    }
}

// d. Check whether any two given cities are connected via road
void checkConnectivity() {
    if (n == 0) {
        printf("Graph is empty! Create the graph first.\n");
        return;
    }

    char city1[30], city2[30];
    int visited[MAX];

    printf("Enter first city: ");
    scanf(" %[^\n]", city1);
    printf("Enter second city: ");
    scanf(" %[^\n]", city2);

    int u = getCityIndex(city1);
    int v = getCityIndex(city2);

    if (u == -1 || v == -1) {
        printf("One or both cities do not exist in the network!\n");
        return;
    }

    bfs(u, visited);

    if (visited[v] == 1) {
        printf("Result: YES, %s and %s are connected via road.\n", city1, city2);
    } else {
        printf("Result: NO, %s and %s are NOT connected via road.\n", city1, city2);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n=== TRANSPORTATION NETWORK MENU ===\n");
        printf("1. Create City Road Graph\n");
        printf("2. Display Graph Representation\n");
        printf("3. Print Reachable Cities from a Given City\n");
        printf("4. Check Connectivity Between Two Cities\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createGraph();
                break;
            case 2:
                displayGraph();
                break;
            case 3:
                printReachableCities();
                break;
            case 4:
                checkConnectivity();
                break;
            case 5:
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Enter 1 to 5.\n");
        }
    }
}

