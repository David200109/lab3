#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

void queue_push(Queue *q, int value)
{
    OBJ *item = malloc(sizeof(OBJ));
    if (item == NULL) {
        fprintf(stderr, "Недостаточно памяти\n");
        exit(1);
    }
    item->data = value;
    item->next = NULL;
    if (q->back == NULL) {
        q->front = item;
    } else {
        q->back->next = item;
    }
    q->back = item;
    q->size++;
}

int queue_pop(Queue *q)
{
    if (q->front == NULL) {
        return 0;
    }
    OBJ *item = q->front;
    int value = item->data;
    q->front = item->next;
    if (q->front == NULL) {
        q->back = NULL;
    }
    q->size--;
    free(item);
    return value;
}

int queue_back(Queue *q)
{
    if (q->back == NULL) {
        return 0;
    }
    return q->back->data;
}
