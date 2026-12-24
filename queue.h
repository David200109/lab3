#ifndef QUEUE_H
#define QUEUE_H

typedef struct tag_obj {
    int data;
    struct tag_obj *next;
} OBJ;

typedef struct {
    OBJ *front;
    OBJ *back;
    int size;
} Queue;

int queue_push(Queue *q, int value);
int queue_pop(Queue *q);
int queue_front(const Queue *q);
int queue_back(const Queue *q);
void queue_move(Queue *from, Queue *to);
void queue_clear(Queue *q);

#endif
