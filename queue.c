#include <stdlib.h>
#include "queue.h"

static void add_back(Queue *q, OBJ *item)
{
    item->next = NULL;
    if (q->back == NULL) {
        q->front = item;
    } else {
        q->back->next = item;
    }
    q->back = item;
    q->size++;
}

int queue_push(Queue *q, int value)
{
    OBJ *item = malloc(sizeof(OBJ));
    if (item == NULL) {
        return 1;
    }
    item->data = value;
    add_back(q, item);
    return 0;
}

static void remove_front(Queue *q)
{
    q->front = q->front->next;
    if (q->front == NULL) {
        q->back = NULL;
    }
    q->size--;
}

int queue_pop(Queue *q)
{
    if (q->front == NULL) {
        return 0;
    }
    OBJ *item = q->front;
    int value = item->data;
    remove_front(q);
    free(item);
    return value;
}

int queue_front(const Queue *q)
{
    return q->front == NULL ? 0 : q->front->data;
}

int queue_back(const Queue *q)
{
    return q->back == NULL ? 0 : q->back->data;
}

// Переносим первый узел в конец очереди без повторного выделения памяти.
void queue_move(Queue *from, Queue *to)
{
    if (from->front != NULL) {
        OBJ *item = from->front;
        remove_front(from);
        add_back(to, item);
    }
}

void queue_clear(Queue *q)
{
    while (q->size > 0) {
        queue_pop(q);
    }
}
