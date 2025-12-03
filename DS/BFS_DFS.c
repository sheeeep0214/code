#include <stdio.h>
#include <stdlib.h>
typedef struct node{
    int data;
    struct node** children;
    int child_count;
}node;
void BFS(node *root){
    node *queue[1000];
    int head=0,tail=0;
    queue[tail++]=root;
    while(head<tail){
        node *current=queue[head++];
        printf("%d ",current->data);
        for(int i=0;i<current->child_count;i++){
            queue[tail++]=current->children[i];
        }
    }
}
void DFS(node *root){
    if(!root) return;
    printf("%d ",root->data);
    for(int i=0;i<root->child_count;i++){
        DFS(root->children[i]);
    }
}

