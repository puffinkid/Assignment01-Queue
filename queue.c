#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void queueInit(Queue* q) {
    q->head = NULL;
    q->tail = NULL;
}

int queueIsEmpty(Queue* q) {
    return (q->head == NULL);
}

int queueEnqueue(Queue* q, User user) {
    QueueNode* node = (QueueNode*)malloc(sizeof(QueueNode));
    if (!node) return 1;

    node->data = user;
    node->next = NULL;

    if (q->tail == NULL) {
        q->head = node;
        q->tail = node;
    }
    else {
        q->tail->next = node;
        q->tail = node;
    }

    return 0;
}

int queueDequeue(Queue* q, User* user) {
    if (queueIsEmpty(q)) return 1;

    QueueNode* temp = q->head;
    *user = temp->data;

    q->head = temp->next;
    if (q->head == NULL)
        q->tail = NULL;

    free(temp);
    return 0;
}

void queueClear(Queue* q) {
    User temp;
    while (!queueIsEmpty(q)) {
        queueDequeue(q, &temp);
    }
}

static void generateRandomUsername(char* username) {
    const char chars[] =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789";

    for (int i = 0; i < USERNAME_LEN; i++) {
        username[i] = chars[rand() % (sizeof(chars) - 1)];
    }
    username[USERNAME_LEN] = '\0';
}

static int randomLevel() {
    return (rand() % 60) + 1;
}

static Faction randomFaction() {
    return rand() % 3;
}

int enqueueRandomUsers(Queue* q, int count) {
    if (count < 0) return 1;

    srand((unsigned int)time(NULL));

    for (int i = 0; i < count; i++) {
        User u;
        generateRandomUsername(u.username);
        u.level = randomLevel();
        u.faction = randomFaction();

        if (queueEnqueue(q, u) != 0)
            return 2;
    }

    return 0;
}

const char* factionToString(Faction f) {
    switch (f) {
    case RED: return "red";
    case BLUE: return "blue";
    case GREEN: return "green";
    default: return "unknown";
    }
}
