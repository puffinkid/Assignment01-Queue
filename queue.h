#ifndef QUEUE_H
#define QUEUE_H

#define USERNAME_LEN 10

typedef enum {
    RED,
    BLUE,
    GREEN
} Faction;

typedef struct {
    char username[USERNAME_LEN + 1];
    int level;      // 1–60
    Faction faction;
} User;

typedef struct QueueNode {
    User data;
    struct QueueNode* next;
} QueueNode;

typedef struct {
    QueueNode* head;
    QueueNode* tail;
} Queue;

/* Required Queue Functions */
void queueInit(Queue* q);
int queueIsEmpty(Queue* q);
int queueEnqueue(Queue* q, User user);
int queueDequeue(Queue* q, User* user);
void queueClear(Queue* q);

/* Random User Generator */
int enqueueRandomUsers(Queue* q, int count);

/* Utility */
const char* factionToString(Faction f);

#endif
