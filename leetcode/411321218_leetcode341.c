#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct queue {
    int *arr;
    int front, rear, size, capacity;
} queue;

typedef struct NestedIterator {
    queue* q;
} NestedIterator;

queue* createQueue(int capacity) {
    queue* q = malloc(sizeof(queue));
    q->capacity = capacity;
    q->front = 0;
    q->rear = -1;
    q->size = 0;
    q->arr = malloc(capacity * sizeof(int));
    return q;
}

bool isEmpty(queue* q) {
    return q->size == 0;
}

void enqueue(queue* q, int val) {
    if (q->size == q->capacity) {
        q->capacity *= 2;
        q->arr = realloc(q->arr, q->capacity * sizeof(int));
    }
    q->rear = (q->rear + 1) % q->capacity;
    q->arr[q->rear] = val;
    q->size++;
}

int dequeue(queue* q) {
    int val = q->arr[q->front];
    q->front = (q->front + 1) % q->capacity;
    q->size--;
    return val;
}

void freeQueue(queue* q) {
    free(q->arr);
    free(q);
}

void flattenToQueue(struct NestedInteger** nestedList, int nestedListSize, queue* q) {
    for (int i = 0; i < nestedListSize; i++) {
        struct NestedInteger* ni = nestedList[i];
        if (NestedIntegerIsInteger(ni)) {
            enqueue(q, NestedIntegerGetInteger(ni));
        } else {
            int subSize = NestedIntegerGetListSize(ni);
            struct NestedInteger** subList = NestedIntegerGetList(ni);
            flattenToQueue(subList, subSize, q);
        }
    }
}

NestedIterator* nestedIterCreate(struct NestedInteger** nestedList, int nestedListSize) {
    NestedIterator* iter = malloc(sizeof(NestedIterator));
    iter->q = createQueue(16);
    flattenToQueue(nestedList, nestedListSize, iter->q);
    return iter;
}

// hasNext
bool nestedIterHasNext(struct NestedIterator* iter) {
    return !isEmpty(iter->q);
}

// next
int nestedIterNext(struct NestedIterator* iter) {
    return dequeue(iter->q);
}

void nestedIterFree(NestedIterator* iter) {
    freeQueue(iter->q);
    free(iter);
}