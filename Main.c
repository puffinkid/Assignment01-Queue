#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {

    if (argc != 2) {
        printf("Usage: %s <number_of_users>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);

    if (n < 0) {
        printf("Error: number_of_users must be >= 0\n");
        return 1;
    }

    Queue q;
    queueInit(&q);

    int rc = enqueueRandomUsers(&q, n);
    if (rc != 0) {
        printf("Error generating users.\n");
        return 1;
    }

    printf("\nDequeuing users:\n\n");

    while (!queueIsEmpty(&q)) {
        User u;

        if (queueDequeue(&q, &u) == 0) {
            printf("Username: %s | Level: %d | Faction: %s\n",
                u.username,
                u.level,
                factionToString(u.faction));
        }
    }

    queueClear(&q);

    printf("\nQueue is empty.\n");

    return 0;
}
