#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
typedef struct binary_tree{
    int data;
    struct binary_tree* left;
    struct binary_tree* right;
}tree;
void insert(tree **root,int val){
    if(!(*root)){
        tree *newtree=(tree*)malloc(sizeof(tree));
        newtree->data=val;
        newtree->left = NULL; 
        newtree->right = NULL;
        (*root)=newtree;
        return;
    }
    if((val<((*root))->data)) insert((&(*root)->left),val);
    else insert((&(*root)->right),val);
}
void print(tree *root){
    if(!root) return;
    print(root->left);
    printf("%d ",root->data);
    print(root->right);
}
bool search(tree *root,int val){
    if(!root) return false;
    if(root->data==val) return true;
    if(val<root->data) return search(root->left,val);
    else return search(root->right,val);
}
int main() {
    tree *root = NULL;
    insert(&root, 5);
    insert(&root, 3);
    insert(&root, 7);
    insert(&root, 4);
    print(root);
    return 0;
}