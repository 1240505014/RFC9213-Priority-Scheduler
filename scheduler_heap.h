#ifndef SCHEDULER_HEAP_H
#define SCHEDULER_HEAP_H

#include "common.h"

typedef struct {
    Request *heapArray;
    int capacity;
    int size;
} PriorityQueue;

void initQueue(PriorityQueue *pq, int initialCapacity);
void push(PriorityQueue *pq, Request req);
Request pop(PriorityQueue *pq);
void freeQueue(PriorityQueue *pq);
void heapifyUp(PriorityQueue *pq, int index);
void heapifyDown(PriorityQueue *pq, int index);
void swap(Request *a, Request *b);

#endif