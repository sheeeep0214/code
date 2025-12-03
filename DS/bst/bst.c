#include "bst.h"
#include <stdio.h>
static void creater(node** root,node** newnode, void* val,CompareFunc cmp){
    if(!(*root)){
        (*newnode)->data=val;
        (*newnode)->left = NULL; 
        (*newnode)->right = NULL;
        (*root)=(*newnode);
        return;
    }
    int compare = cmp(val, (*root)->data);
    if (compare < 0) creater((&(*root)->left),newnode, val, cmp);
    else if (compare==0) return;
    else creater((&(*root)->right),newnode, val, cmp);
}

void insert(node** root,node** newnode ,void* val, CompareFunc cmp){
    creater(root,newnode, val, cmp);
}

node* search(node* root, void* val, CompareFunc cmp) {
    if (root == NULL) return NULL;
    int compare = cmp(val, root->data);
    if (compare == 0) return root;
    else if (compare < 0) return search(root->left, val, cmp);
    else return search(root->right, val, cmp);
}

node* leftmost(node* root){
    if(root->left==NULL) return root;
    return leftmost(root->left);
}

node* rightmost(node* root){
    if(root->right==NULL) return root;
    return rightmost(root->right);
}

node* getPred(node* root, void* val, CompareFunc cmp) {
    node* target = search(root, val, cmp);
    if (target == NULL) return NULL;
    return leftmost(target);
}

node* getSucc(node* root, void* val, CompareFunc cmp) {
    node* target = search(root, val, cmp);
    if (target == NULL) return NULL;
    return rightmost(target);
}
node* deleteNode(node** root, void* val, CompareFunc cmp) {
    if (*root == NULL) return NULL;
    int compare = cmp(val, (*root)->data);
    if (compare < 0)
        return deleteNode(&((*root)->left), val, cmp);
    else if (compare > 0)
        return deleteNode(&((*root)->right), val, cmp);
    else {
        node* target = *root;
        if (target->left == NULL && target->right == NULL) {
            *root = NULL;
            return target;
        }
        else if (target->left == NULL) {
            *root = target->right;
            return target;
        }
        else if (target->right == NULL) {
            *root = target->left;
            return target;
        }
        else {
            node* succ = leftmost(target->right);
            (*root)->data = succ->data;
            return deleteNode(&((*root)->right), succ->data, cmp);
        }
    }
}