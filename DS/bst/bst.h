#ifndef BST_H
#define BST_H
typedef struct Node {
    void* data;
    struct Node* left;
    struct Node* right;
} node;
typedef int (*CompareFunc)(void*, void*);
void insert(node** root, node** newnode, void* val, CompareFunc cmp);
node* search(node* root, void* val, CompareFunc cmp);
node* leftmost(node* root);
node* rightmost(node* root);
node* getPred(node* root, void* val, CompareFunc cmp);
node* getSucc(node* root, void* val, CompareFunc cmp);
node* deleteNode(node** root, void* val, CompareFunc cmp);
#endif
