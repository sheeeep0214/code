#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct Stack {
    char* data;
    struct Stack* next;
} Stack;

void push(Stack** top, const char* data) {
    Stack* newNode = (Stack*)malloc(sizeof(Stack));
    if (!newNode) return;
    newNode->data = data; 
    newNode->next = *top;
    *top = newNode;
}

char* pop(Stack** top) {
    if (!top || !*top) return NULL;
    Stack* temp = *top;
    char* popped = temp->data;
    *top = (*top)->next;
    free(temp);
    return popped;
}

char* simplifyPath(char* path) {
    char *token = strtok(path, "/");
    Stack* top = NULL;
     while (token != NULL) {
        if (strcmp(token, ".") == 0){
            token = strtok(NULL, "/");
             continue;
        }
        else if (strcmp(token, "..") == 0) {
            pop(&top);
        } 
        else push(&top, token);
        token = strtok(NULL, "/");
    }
    char* parts[3001];
    int count = 0;
    Stack* cur = top;
    int totalLen = 1;
    while (cur) {
        totalLen += strlen(cur->data) + 1;
        cur = cur->next;
    }
    while(top) parts[count++] = pop(&top);
    char* result = (char*)malloc(totalLen+1);
    result[0]='\0';
    if (count == 0) {
        strcpy(result, "/");
    }
    else{
        for(int i = count - 1; i >= 0; i--) {
            strcat(result, "/");
            strcat(result, parts[i]);
        }
    }
    return result;
}