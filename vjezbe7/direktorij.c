#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50

typedef struct _directory* dirPosition;
typedef struct _directory {
    char name[MAX_NAME];
    dirPosition next;
    dirPosition subDirPosition;
} Directory;

typedef struct _stack* stackPos;
typedef struct _stack {
    dirPosition dirLevel;
    stackPos next;
} Stack;

dirPosition createDir(const char* name);
void makeDir(dirPosition current, const char* name);
dirPosition changeDir(dirPosition current, stackPos stackHead, const char* name);
int push(stackPos head, dirPosition dir);
dirPosition goUp(dirPosition current, stackPos stackHead);
dirPosition pop(stackPos head);
void printDir(dirPosition current, int height);
void freeStack(stackPos head);
void freeTree(dirPosition root);

int main() {
    dirPosition root = createDir("Strukture podataka");
    if (!root) return 1;

    Stack stackHead = { NULL, NULL };
    dirPosition current = root;
    int choice;
    char name[MAX_NAME];

    do {
        printf("\n--- Trenutni direktorij: %s ---\n", current->name);
        printf("Upisi broj od 1 do 5:\n");
        printf("1 - md naziv\n");
        printf("2 - cd naziv\n");
        printf("3 - cd..\n");
        printf("4 - dir\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = 0;
        }

        switch (choice) {
        case 1:
            printf("Unesite naziv direktorija: ");
            scanf("%49s", name);
            makeDir(current, name);
            break;
        case 2:
            printf("Unesite naziv direktorija: ");
            scanf("%49s", name);
            current = changeDir(current, &stackHead, name);
            break;
        case 3:
            current = goUp(current, &stackHead);
            break;
        case 4:
            printf("\nSadrzaj [%s]:\n", current->name);
            if (current->subDirPosition == NULL) {
                printf("  (prazno)\n");
            }
            else {
                printDir(current, 1);
            }
            break;
        case 5:
            freeStack(&stackHead);
            freeTree(root);
            printf("Memorija oslobodena. Izlaz.\n");
            break;
        default:
            printf("Nepoznata naredba!\n");
        }
    } while (choice != 5);

    return 0;
}

dirPosition createDir(const char* name) {
    dirPosition newDir = (dirPosition)malloc(sizeof(Directory));
    if (!newDir) {
        printf("Greska pri alokaciji memorije!\n");
        return NULL;
    }
    strcpy(newDir->name, name);
    newDir->next = NULL;
    newDir->subDirPosition = NULL;
    return newDir;
}

void makeDir(dirPosition current, const char* name) {
    dirPosition prev = NULL;
    dirPosition temp = current->subDirPosition;

    while (temp != NULL && strcmp(temp->name, name) < 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp != NULL && strcmp(temp->name, name) == 0) {
        printf("Direktorij '%s' vec postoji!\n", name);
        return;
    }

    dirPosition newDir = createDir(name);
    if (!newDir) return;

    if (prev == NULL) {
        newDir->next = current->subDirPosition;
        current->subDirPosition = newDir;
    }
    else {
        newDir->next = temp;
        prev->next = newDir;
    }
}

dirPosition changeDir(dirPosition current, stackPos stackHead, const char* name) {
    dirPosition temp = current->subDirPosition;
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            push(stackHead, current);
            return temp;
        }
        temp = temp->next;
    }
    printf("Direktorij '%s' nije pronaden!\n", name);
    return current;
}

int push(stackPos head, dirPosition dir) {
    stackPos newNode = (stackPos)malloc(sizeof(Stack));
    if (!newNode) return -1;

    newNode->dirLevel = dir;
    newNode->next = head->next;
    head->next = newNode;
    return 0;
}

dirPosition goUp(dirPosition current, stackPos stackHead) {
    dirPosition parent = pop(stackHead);
    if (parent == NULL) {
        printf("Vec ste u korijenskom direktoriju!\n");
        return current;
    }
    return parent;
}

dirPosition pop(stackPos head) {
    if (head->next == NULL) {
        return NULL;
    }
    stackPos temp = head->next;
    dirPosition dir = temp->dirLevel;
    head->next = temp->next;
    free(temp);
    return dir;
}

void printDir(dirPosition current, int height) {
    dirPosition currentSubDir = NULL;
    if (current->subDirPosition != NULL) {
        currentSubDir = current->subDirPosition;
        while (currentSubDir != NULL) {
            for (int i = 0; i < height; i++) {
                printf("  ");
            }
            printf("%s\n", currentSubDir->name);
            printDir(currentSubDir, height + 1);
            currentSubDir = currentSubDir->next;
        }
    }
}

void freeStack(stackPos head) {
    while (head->next != NULL) {
        pop(head);
    }
}

void freeTree(dirPosition root) {
    if (root == NULL) return;
    freeTree(root->subDirPosition);
    freeTree(root->next);
    free(root);
}
