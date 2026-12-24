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

void queue_push(Queue *q, int value);
int queue_pop(Queue *q);
int queue_back(Queue *q);

#endif
