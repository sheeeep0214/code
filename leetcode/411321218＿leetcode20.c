#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Stack {
    char data;
    struct Stack* next;
} Stack;

void push(Stack** top, char data) {
    Stack* newNode = (Stack*)malloc(sizeof(Stack));
    if (!newNode) return;
    newNode->data = data;
    newNode->next = *top;
    *top = newNode;
}

char pop(Stack** top) {
    if (!top || !*top) return '\0';
    Stack* temp = *top;
    char popped = temp->data;
    *top = (*top)->next;
    free(temp);
    return popped;
}

bool isValid(char* s) {
    if (!s) return false;  
    Stack* top = NULL; 

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '(' || s[i] == '{' || s[i] == '[') {
            push(&top, s[i]);
        } else if (s[i] == ')') {
            if (pop(&top) != '(') return false;
        } else if (s[i] == '}') {
            if (pop(&top) != '{') return false;
        } else if (s[i] == ']') {
            if (pop(&top) != '[') return false;
        }
    }
    bool valid = (top == NULL);
    while (top) pop(&top);
    return valid;
}