#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256
#define MAX_NAME 64
#define DATE_LEN 11

typedef struct _item* ItemPosition;
typedef struct _item {
    char name[MAX_NAME];
    int quantity;
    double price;
    ItemPosition next;
} Item;

typedef struct _receipt* ReceiptPosition;
typedef struct _receipt {
    char date[DATE_LEN];
    Item itemHead;
    ReceiptPosition next;
} Receipt;

int readAllReceipts(ReceiptPosition head, const char* masterFileName);
int readSingleReceipt(ReceiptPosition head, const char* fileName);
ReceiptPosition createReceipt(const char* date);
int insertReceiptSorted(ReceiptPosition head, ReceiptPosition newReceipt);
ItemPosition createItem(const char* name, int quantity, double price);
int insertItemSorted(ItemPosition head, ItemPosition newItem);
int mergeItems(ItemPosition destHead, ItemPosition srcHead);
void queryItemInPeriod(ReceiptPosition head);
void freeAll(ReceiptPosition head);

int main() {
    Receipt receiptHead;
    receiptHead.date[0] = '\0';
    receiptHead.itemHead.next = NULL;
    receiptHead.next = NULL;

    if (readAllReceipts(&receiptHead, "racuni.txt") != 0) {
        printf("Greska pri citanju datoteke racuni.txt!\n");
        return 1;
    }

    queryItemInPeriod(&receiptHead);
    freeAll(&receiptHead);

    return 0;
}

int readAllReceipts(ReceiptPosition head, const char* masterFileName) {
    char fileName[MAX_NAME];
    FILE* fp = fopen(masterFileName, "r");
    if (!fp) {
        return -1;
    }

    while (fscanf(fp, " %63s", fileName) == 1) {
        if (readSingleReceipt(head, fileName) != 0) {
            printf("Upozorenje: Nije moguce otvoriti datoteku %s\n", fileName);
        }
    }

    fclose(fp);
    return 0;
}

int readSingleReceipt(ReceiptPosition head, const char* fileName) {
    char date[DATE_LEN];
    char line[MAX_LINE];
    char itemName[MAX_NAME];
    int quantity = 0;
    double price = 0.0;
    ReceiptPosition newReceipt = NULL;
    FILE* fp = fopen(fileName, "r");

    if (!fp) {
        return -1;
    }

    if (fscanf(fp, " %10s", date) != 1) {
        fclose(fp);
        return -1;
    }

    newReceipt = createReceipt(date);
    if (!newReceipt) {
        fclose(fp);
        return -1;
    }

    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, " %63[^,], %d, %lf", itemName, &quantity, &price) == 3) {
            ItemPosition newItem = createItem(itemName, quantity, price);
            if (newItem) {
                insertItemSorted(&newReceipt->itemHead, newItem);
            }
        }
    }

    fclose(fp);
    insertReceiptSorted(head, newReceipt);
    return 0;
}

ReceiptPosition createReceipt(const char* date) {
    ReceiptPosition newNode = (ReceiptPosition)malloc(sizeof(Receipt));
    if (!newNode) {
        return NULL;
    }
    strcpy(newNode->date, date);
    newNode->itemHead.next = NULL;
    newNode->next = NULL;
    return newNode;
}

int insertReceiptSorted(ReceiptPosition head, ReceiptPosition newReceipt) {
    ReceiptPosition current = head;

    while (current->next != NULL && strcmp(current->next->date, newReceipt->date) < 0) {
        current = current->next;
    }

    if (current->next != NULL && strcmp(current->next->date, newReceipt->date) == 0) {
        mergeItems(&current->next->itemHead, &newReceipt->itemHead);
        free(newReceipt);
        return 0;
    }

    newReceipt->next = current->next;
    current->next = newReceipt;
    return 0;
}

ItemPosition createItem(const char* name, int quantity, double price) {
    ItemPosition newNode = (ItemPosition)malloc(sizeof(Item));
    if (!newNode) {
        return NULL;
    }
    strcpy(newNode->name, name);
    newNode->quantity = quantity;
    newNode->price = price;
    newNode->next = NULL;
    return newNode;
}

int insertItemSorted(ItemPosition head, ItemPosition newItem) {
    ItemPosition current = head;

    while (current->next != NULL && strcmp(current->next->name, newItem->name) < 0) {
        current = current->next;
    }

    if (current->next != NULL &&
        strcmp(current->next->name, newItem->name) == 0 &&
        current->next->price == newItem->price) {
        current->next->quantity += newItem->quantity;
        free(newItem);
        return 0;
    }

    newItem->next = current->next;
    current->next = newItem;
    return 0;
}

int mergeItems(ItemPosition destHead, ItemPosition srcHead) {
    ItemPosition current = srcHead->next;
    while (current != NULL) {
        ItemPosition nextItem = current->next;
        current->next = NULL;
        insertItemSorted(destHead, current);
        current = nextItem;
    }
    srcHead->next = NULL;
    return 0;
}

void queryItemInPeriod(ReceiptPosition head) {
    char targetItem[MAX_NAME];
    char startDate[DATE_LEN];
    char endDate[DATE_LEN];
    int totalQuantity = 0;
    double totalSpent = 0.0;
    ReceiptPosition currReceipt = head->next;

    printf("Unesite naziv artikla: ");
    scanf(" %63[^\n]", targetItem);

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf(" %10s", startDate);

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf(" %10s", endDate);

    while (currReceipt != NULL) {
        if (strcmp(currReceipt->date, startDate) >= 0 && strcmp(currReceipt->date, endDate) <= 0) {
            ItemPosition currItem = currReceipt->itemHead.next;
            while (currItem != NULL) {
                int cmp = strcmp(currItem->name, targetItem);
                if (cmp == 0) {
                    totalQuantity += currItem->quantity;
                    totalSpent += currItem->quantity * currItem->price;
                }
                else if (cmp > 0) {
                    break;
                }
                currItem = currItem->next;
            }
        }
        else if (strcmp(currReceipt->date, endDate) > 0) {
            break;
        }
        currReceipt = currReceipt->next;
    }

    printf("\nRezultati za artikl '%s' (%s do %s):\n", targetItem, startDate, endDate);
    printf("Ukupna kupljena kolicina: %d\n", totalQuantity);
    printf("Ukupno potroseno novca: %.2lf\n", totalSpent);
}

void freeAll(ReceiptPosition head) {
    ReceiptPosition currReceipt = head->next;
    while (currReceipt != NULL) {
        ItemPosition currItem = currReceipt->itemHead.next;
        ReceiptPosition tempReceipt = currReceipt;

        while (currItem != NULL) {
            ItemPosition tempItem = currItem;
            currItem = currItem->next;
            free(tempItem);
        }

        currReceipt = currReceipt->next;
        free(tempReceipt);
    }
    head->next = NULL;
}