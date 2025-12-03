#include <stdio.h>
#include <stdlib.h>
typedef struct heap
{
    int *arr;
    int size, cap;
} heap;
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}
void push(heap *h, int val)
{
    if (h->size >= h->cap)
    {
        h->cap *= 2;
        h->arr = (int *)realloc(h->arr, sizeof(int) * h->cap);
    }
    h->arr[h->size++] = val;
    int index = h->size - 1;
    while (index > 0)
    {
        int parent = (index - 1) / 2;
        if (h->arr[parent] > h->arr[index])
        {
            swap(&h->arr[parent], &h->arr[index]);
            index = parent;
        }
        else
        {
            break;
        }
    }
}
void pop(heap *h)
{
    if (h->size == 0)
        return;
    int val = h->arr[0];
    h->arr[0] = h->arr[--h->size];
    int index = 0;
    while (index < h->size)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;
        if (left < h->size && h->arr[left] < h->arr[smallest])
        {
            smallest = left;
        }
        if (right < h->size && h->arr[right] < h->arr[smallest])
        {
            smallest = right;
        }
        if (smallest != index)
        {
            swap(&h->arr[smallest], &h->arr[index]);
            index = smallest;
        }
        else
        {
            break;
        }
    }
}
struct ListNode *mergeKLists(struct ListNode **lists, int listsSize)
{
    if (listsSize == 0)
        return NULL;
    heap h;
    h.arr = (int *)malloc(sizeof(int) * 1);
    h.size = 0;
    h.cap = 1;
    for (int i = 0; i < listsSize; i++)
    {
        struct ListNode *curr = lists[i];
        while (curr)
        {
            push(&h, curr->val);
            curr = curr->next;
        }
    }
    if (h.size == 0)
        return NULL;
    struct ListNode *result = (struct ListNode *)malloc(sizeof(struct ListNode));
    struct ListNode *tail = result;
    result->val = h.arr[0];
    result->next = NULL;
    pop(&h);
    while (h.size > 0)
    {
        int val = h.arr[0];
        pop(&h);
        struct ListNode *newnode = (struct ListNode *)malloc(sizeof(struct ListNode));
        newnode->val = val;
        newnode->next = NULL;
        tail->next = newnode;
        tail = tail->next;
    }
    return result;
}