#include <stdio.h>
#include <string.h>

#define SIZE 50

typedef struct {
    char pNum[30], name[50], mNum[30], desc[100];
    int active; // 0 = empty, 1 = occupied, -1 = deleted
} Part;

Part table[SIZE];

int hash(const char *s) {
    int h = 0;
    while (*s) h = (h * 31 + *s++) % SIZE;
    return h;
}

int findSlot(const char *key, int byModel) {
    int start = byModel ? 0 : hash(key);
    for (int i = 0; i < SIZE; i++) {
        int idx = (start + i) % SIZE;
        if (table[idx].active == 0 && !byModel) return -1;
        if (table[idx].active == 1) {
            if ((!byModel && strcmp(table[idx].pNum, key) == 0) ||
                (byModel && strcmp(table[idx].mNum, key) == 0))
                return idx;
        }
    }
    return -1;
}

void addPart() {
    Part p;
    printf("Part Number: "); scanf(" %[^\n]", p.pNum);
    if (findSlot(p.pNum, 0) != -1) { printf("Already exists!\n"); return; }
    printf("Part Name: ");   scanf(" %[^\n]", p.name);
    printf("Model Number: ");scanf(" %[^\n]", p.mNum);
    printf("Description: "); scanf(" %[^\n]", p.desc);
    p.active = 1;

    int start = hash(p.pNum);
    for (int i = 0; i < SIZE; i++) {
        int idx = (start + i) % SIZE;
        if (table[idx].active != 1) {
            table[idx] = p;
            printf("Added!\n");
            return;
        }
    }
    printf("Table full!\n");
}

void searchOrRemove(int isRemove) {
    int byModel;
    char key[30];
    printf("By 1.PartNo  2.ModelNo: "); scanf("%d", &byModel);
    printf("Enter key: "); scanf(" %[^\n]", key);

    int idx = findSlot(key, byModel == 2);
    if (idx == -1) { printf("Not found!\n"); return; }

    if (isRemove) {
        table[idx].active = -1;
        printf("Removed %s.\n", table[idx].pNum);
    } else {
        printf("\nPart: %s | Name: %s | Model: %s | Desc: %s\n",
               table[idx].pNum, table[idx].name, table[idx].mNum, table[idx].desc);
    }
}

int main() {
    int ch;
    while (1) {
        printf("\n1.Add  2.Remove  3.Search  4.Exit\nChoice: ");
        if (scanf("%d", &ch) != 1 || ch == 4) break;
        if (ch == 1) addPart();
        else if (ch == 2) searchOrRemove(1);
        else if (ch == 3) searchOrRemove(0);
    }
    return 0;
}

