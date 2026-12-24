#include "sort.h"

// Прямой выбор. За проход переносим один минимум в конец результата.
void selection_sort(Queue *q)
{
    Queue sorted = {0};
    while (q->size > 0) {
        Queue min = {0};
        Queue rest = {0};
        queue_move(q, &min);
        while (q->size > 0) {
            if (queue_front(q) < queue_front(&min)) {
                queue_move(&min, &rest);
                queue_move(q, &min);
            } else {
                queue_move(q, &rest);
            }
        }
        queue_move(&min, &sorted);
        *q = rest;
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
    for (int i = 0; i < (q->size + 1) / 2; i++) {
        queue_move(q, q);
    }
    int pivot = queue_back(q);

    while (q->size > 0) {
        int value = queue_front(q);
        if (value < pivot) {
            queue_move(q, &less);
        } else if (value > pivot) {
            queue_move(q, &greater);
        } else {
            queue_move(q, &equal);
        }
    }
    quick_sort(&less);
    quick_sort(&greater);

    *q = less;
    while (equal.size > 0) {
        queue_move(&equal, q);
    }
    while (greater.size > 0) {
        queue_move(&greater, q);
    }
}
