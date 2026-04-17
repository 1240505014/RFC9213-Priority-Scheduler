#include <stdlib.h>
#include "scheduler_heap.h"

void initQueue(PriorityQueue *pq, int initialCapacity) {
    pq->capacity = initialCapacity;
    pq->size = 0;
    pq->heapArray = (Request *)malloc(sizeof(Request) * pq->capacity);
}

void swap(Request *a, Request *b) {
    Request temp = *a;
    *a = *b;
    *b = temp;
}

void push(PriorityQueue *pq, Request req) {
    if (pq->size == pq->capacity) {
        pq->capacity *= 2;
        pq->heapArray = (Request *)realloc(pq->heapArray, sizeof(Request) * pq->capacity);
    }
    pq->heapArray[pq->size] = req;
    heapifyUp(pq, pq->size);
    pq->size++;
}

void heapifyUp(PriorityQueue *pq, int index) {
    int parent = (index - 1) / 2;
    if (index > 0 && pq->heapArray[index].priority < pq->heapArray[parent].priority) {
        swap(&pq->heapArray[index], &pq->heapArray[parent]);
        heapifyUp(pq, parent);
    }
}

Request pop(PriorityQueue *pq) {
    Request root = pq->heapArray[0];
    pq->heapArray[0] = pq->heapArray[pq->size - 1];
    pq->size--;
    heapifyDown(pq, 0);
    return root;
}

void heapifyDown(PriorityQueue *pq, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < pq->size && pq->heapArray[left].priority < pq->heapArray[smallest].priority)
        smallest = left;
    if (right < pq->size && pq->heapArray[right].priority < pq->heapArray[smallest].priority)
        smallest = right;

    if (smallest != index) {
        swap(&pq->heapArray[index], &pq->heapArray[smallest]);
        heapifyDown(pq, smallest);
    }
}

void freeQueue(PriorityQueue *pq) {
    free(pq->heapArray);
}