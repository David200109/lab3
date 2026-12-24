#include "sort.h"

// Прямой выбор. За проход переносим один минимум в конец результата.
void selection_sort(Queue *q)
{
    Queue sorted = {0};
    while (q->size > 0) {
        int n = q->size;
        int min = queue_pop(q);
        for (int i = 1; i < n; i++) {
            int value = queue_pop(q);
            if (value < min) {
                queue_push(q, min);
                min = value;
            } else {
                queue_push(q, value);
            }
        }
        queue_push(&sorted, min);
    }
    *q = sorted;
}

// Быстрая сортировка. Опорное значение берём из середины очереди.
void quick_sort(Queue *q)
{
    if (q->size < 2) {
        return;
    }
    Queue less = {0};
    Queue equal = {0};
    Queue greater = {0};
    int middle = (q->size + 1) / 2;
    for (int i = 0; i < middle; i++) {
        int value = queue_pop(q);
        queue_push(q, value);
    }
    int pivot = queue_back(q);

    while (q->size > 0) {
        int value = queue_pop(q);
        if (value < pivot) {
            queue_push(&less, value);
        } else if (value > pivot) {
            queue_push(&greater, value);
        } else {
            queue_push(&equal, value);
        }
    }
    quick_sort(&less);
    quick_sort(&greater);

    *q = less;
    while (equal.size > 0) {
        int value = queue_pop(&equal);
        queue_push(q, value);
    }
    while (greater.size > 0) {
        int value = queue_pop(&greater);
        queue_push(q, value);
    }
}
