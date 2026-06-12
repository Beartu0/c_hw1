#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UZUN 100

typedef struct Todo {
    char ad[UZUN];
    int oncelik;
    struct Todo *next;
    struct Todo *prev;
    struct Todo *nextPriority;
    struct Todo *prevPriority;
} Todo;

void enterSil(char yazi[]) {
    int n = strlen(yazi);
    if (n > 0 && yazi[n - 1] == '\n') {
        yazi[n - 1] = '\0';
    }
}

Todo *createNode(char ad[], int oncelik) {
    Todo *yeni = (Todo *)malloc(sizeof(Todo));

    strcpy(yeni->ad, ad);
    yeni->oncelik = oncelik;
    yeni->next = NULL;
    yeni->prev = NULL;
    yeni->nextPriority = NULL;
    yeni->prevPriority = NULL;

    return yeni;
}

void addItem(Todo **head, Todo **tail, Todo **headPriority, Todo **tailPriority) {
    char ad[UZUN];
    int oncelik;
    Todo *yeni, *gez;

    printf("Item name: ");
    fgets(ad, UZUN, stdin);
    enterSil(ad);

    printf("Priority: ");
    scanf("%d", &oncelik);
    getchar();

    yeni = createNode(ad, oncelik);

    if (*head == NULL) {
        *head = yeni;
        *tail = yeni;
    } else {
        (*tail)->next = yeni;
        yeni->prev = *tail;
        *tail = yeni;
    }

    if (*headPriority == NULL) {
        *headPriority = yeni;
        *tailPriority = yeni;
    } else if (yeni->oncelik > (*headPriority)->oncelik) {
        yeni->nextPriority = *headPriority;
        (*headPriority)->prevPriority = yeni;
        *headPriority = yeni;
    } else {
        gez = *headPriority;
        while (gez->nextPriority != NULL && gez->nextPriority->oncelik >= yeni->oncelik) {
            gez = gez->nextPriority;
        }

        yeni->nextPriority = gez->nextPriority;
        yeni->prevPriority = gez;

        if (gez->nextPriority != NULL) {
            gez->nextPriority->prevPriority = yeni;
        } else {
            *tailPriority = yeni;
        }

        gez->nextPriority = yeni;
    }

    printf("Item added.\n");
}

void removeItem(Todo **head, Todo **tail, Todo **headPriority, Todo **tailPriority) {
    char ad[UZUN];
    Todo *gez = *head;
    Todo *sonraki;

    printf("Item name to remove: ");
    fgets(ad, UZUN, stdin);
    enterSil(ad);

    while (gez != NULL) {
        sonraki = gez->next;

        if (strcmp(gez->ad, ad) == 0) {
            if (gez->prev != NULL) gez->prev->next = gez->next;
            else *head = gez->next;

            if (gez->next != NULL) gez->next->prev = gez->prev;
            else *tail = gez->prev;

            if (gez->prevPriority != NULL) gez->prevPriority->nextPriority = gez->nextPriority;
            else *headPriority = gez->nextPriority;

            if (gez->nextPriority != NULL) gez->nextPriority->prevPriority = gez->prevPriority;
            else *tailPriority = gez->prevPriority;

            free(gez);
        }

        gez = sonraki;
    }
}

void printList(Todo *head, Todo *headPriority) {
    Todo *gez;
    int secim;

    printf("Select order (1: FIFO, 2: Priority): ");
    scanf("%d", &secim);
    getchar();

    if (secim == 1) {
        gez = head;
        while (gez != NULL) {
            printf("%s - %d\n", gez->ad, gez->oncelik);
            gez = gez->next;
        }
    } else {
        gez = headPriority;
        while (gez != NULL) {
            printf("%s - %d\n", gez->ad, gez->oncelik);
            gez = gez->nextPriority;
        }
    }
}

void search(Todo *head) {
    char aranan[UZUN];
    Todo *gez = head;

    printf("Search word: ");
    fgets(aranan, UZUN, stdin);
    enterSil(aranan);

    while (gez != NULL) {
        if (strstr(gez->ad, aranan) != NULL) {
            printf("%s - %d\n", gez->ad, gez->oncelik);
        }
        gez = gez->next;
    }
}

void nextTask(Todo *head, Todo *headPriority) {
    if (head != NULL) {
        printf("FIFO next task: %s - %d\n", head->ad, head->oncelik);
    }

    if (headPriority != NULL) {
        printf("Priority next task: %s - %d\n", headPriority->ad, headPriority->oncelik);
    }
}

int main(void) {
    Todo *head = NULL, *tail = NULL;
    Todo *headPriority = NULL, *tailPriority = NULL;
    Todo *gez;
    int secim;

    do {
        printf("\n1. Add item\n");
        printf("2. Remove item\n");
        printf("3. Print list\n");
        printf("4. Search\n");
        printf("5. Next task\n");
        printf("6. Exit\n");
        printf("Choice: ");
        scanf("%d", &secim);
        getchar();

        if (secim == 1) addItem(&head, &tail, &headPriority, &tailPriority);
        else if (secim == 2) removeItem(&head, &tail, &headPriority, &tailPriority);
        else if (secim == 3) printList(head, headPriority);
        else if (secim == 4) search(head);
        else if (secim == 5) nextTask(head, headPriority);
    } while (secim != 6);

    while (head != NULL) {
        gez = head->next;
        free(head);
        head = gez;
    }

    return 0;
}
