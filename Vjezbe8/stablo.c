#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

struct _node;
typedef struct _node* Position;
typedef struct _node {
    int element;
    Position left;
    Position right;
} Node;

struct _queueNode;
typedef struct _queueNode* QueuePos;
typedef struct _queueNode {
    Position treeNode;
    QueuePos next;
} QueueNode;

Position createNode(int element);
Position insertElement(Position root, int element);
Position findElement(Position root, int element);
Position findMin(Position root);
Position deleteElement(Position root, int element);

void printInorder(Position root);
void printPreorder(Position root);
void printPostorder(Position root);
void printLevelOrder(Position root);

int enqueue(QueuePos head, Position treeNode);
Position dequeue(QueuePos head);
void freeTree(Position root);

int main() {
    Position root = NULL;
    Position found = NULL;
    int choice = 0, value = 0;

    while (1) {
        printf("\n--- BINARNO STABLO PRETRAZIVANJA ---\n");
        printf("1 - Unos novog elementa\n");
        printf("2 - Ispis (Inorder)\n");
        printf("3 - Ispis (Preorder)\n");
        printf("4 - Ispis (Postorder)\n");
        printf("5 - Ispis (Level order)\n");
        printf("6 - Pronalazenje elementa\n");
        printf("7 - Brisanje elementa\n");
        printf("0 - Izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &choice) != 1) {
            printf("Neispravan unos!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
        case 1:
            printf("Unesite vrijednost elementa: ");
            scanf("%d", &value);
            root = insertElement(root, value);
            break;
        case 2:
            printf("Inorder ispis: ");
            printInorder(root);
            printf("\n");
            break;
        case 3:
            printf("Preorder ispis: ");
            printPreorder(root);
            printf("\n");
            break;
        case 4:
            printf("Postorder ispis: ");
            printPostorder(root);
            printf("\n");
            break;
        case 5:
            printf("Level order ispis: ");
            printLevelOrder(root);
            printf("\n");
            break;
        case 6:
            printf("Unesite element koji trazite: ");
            scanf("%d", &value);
            found = findElement(root, value);
            if (found != NULL)
                printf("Element %d je pronaden na adresi %p.\n", found->element, (void*)found);
            else
                printf("Element %d ne postoji u stablu.\n", value);
            break;
        case 7:
            printf("Unesite element za brisanje: ");
            scanf("%d", &value);
            root = deleteElement(root, value);
            break;
        case 0:
            freeTree(root);
            return 0;
        default:
            printf("Nepostojeca opcija!\n");
        }
    }

    return 0;
}

Position createNode(int element) {
    Position newNode = (Position)malloc(sizeof(Node));
    if (!newNode) {
        printf("Greska pri alokaciji memorije!\n");
        return NULL;
    }

    newNode->element = element;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

Position insertElement(Position root, int element) {
    if (root == NULL) {
        return createNode(element);
    }

    if (element < root->element) {
        root->left = insertElement(root->left, element);
    }
    else if (element > root->element) {
        root->right = insertElement(root->right, element);
    }
    else {
        printf("Element %d vec postoji u stablu!\n", element);
    }

    return root;
}

Position findElement(Position root, int element) {
    if (root == NULL) {
        return NULL;
    }

    if (element < root->element) {
        return findElement(root->left, element);
    }
    else if (element > root->element) {
        return findElement(root->right, element);
    }

    return root;
}

Position findMin(Position root) {
    if (root == NULL) {
        return NULL;
    }

    while (root->left != NULL) {
        root = root->left;
    }

    return root;
}

Position deleteElement(Position root, int element) {
    Position temp = NULL;

    if (root == NULL) {
        printf("Element %d nije pronaden u stablu.\n", element);
        return NULL;
    }

    if (element < root->element) {
        root->left = deleteElement(root->left, element);
    }
    else if (element > root->element) {
        root->right = deleteElement(root->right, element);
    }
    else {
        if (root->left != NULL && root->right != NULL) {
            temp = findMin(root->right);
            root->element = temp->element;
            root->right = deleteElement(root->right, temp->element);
        }
        else {
            temp = root;
            if (root->left == NULL) {
                root = root->right;
            }
            else if (root->right == NULL) {
                root = root->left;
            }
            free(temp);
        }
    }

    return root;
}

void printInorder(Position root) {
    if (root != NULL) {
        printInorder(root->left);
        printf("%d ", root->element);
        printInorder(root->right);
    }
}

void printPreorder(Position root) {
    if (root != NULL) {
        printf("%d ", root->element);
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(Position root) {
    if (root != NULL) {
        printPostorder(root->left);
        printPostorder(root->right);
        printf("%d ", root->element);
    }
}

int enqueue(QueuePos head, Position treeNode) {
    QueuePos newNode = (QueuePos)malloc(sizeof(QueueNode));
    if (!newNode) {
        printf("Greska pri alokaciji memorije!\n");
        return 1;
    }

    newNode->treeNode = treeNode;
    newNode->next = NULL;

    while (head->next != NULL) {
        head = head->next;
    }
    head->next = newNode;

    return 0;
}

Position dequeue(QueuePos head) {
    if (head->next == NULL) {
        return NULL;
    }

    QueuePos temp = head->next;
    Position treeNode = temp->treeNode;
    head->next = temp->next;
    free(temp);

    return treeNode;
}

void printLevelOrder(Position root) {
    if (root == NULL) {
        return;
    }

    QueueNode head = { .treeNode = NULL, .next = NULL };
    if (enqueue(&head, root) != 0) {
        return;
    }

    while (head.next != NULL) {
        Position current = dequeue(&head);
        printf("%d ", current->element);

        if (current->left != NULL) {
            enqueue(&head, current->left);
        }
        if (current->right != NULL) {
            enqueue(&head, current->right);
        }
    }
}

void freeTree(Position root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}
