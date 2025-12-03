#include <stdio.h>
#include <stdlib.h>
typedef struct link{
    int val;
    struct link* next;
}link;
void push(link **head,int num){
    link *newlink=(link*)malloc(sizeof(link));
    newlink->val=num;
    newlink->next=*head;
    *head=newlink;
}
int pop(link **head){
    link *temp=(*head)->next;
    int val=(*head)->val;
    free(*head);
    (*head)=temp;
    return val;
}
int main(){
    link *stack = NULL;
    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 20);
    push(&stack, 20);
    push(&stack, 20);
    push(&stack, 20);
    push(&stack, 20);
    printf("%d\n", pop(&stack)); // 20
    printf("%d\n", pop(&stack)); // 10
    printf("%d\n", pop(&stack)); // Stack is empty!
    printf("%d\n", pop(&stack));
    printf("%d\n", pop(&stack));
    printf("%d\n", pop(&stack));
    printf("%d\n", pop(&stack));
}