#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

int compareInt(void* a, void* b) {
    return (*(int*)a - *(int*)b);
}

int main() {
    node* root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80};

    // 插入節點
    for (int i = 0; i < 7; i++) {
        node* newnode = (node*)malloc(sizeof(node)); // 使用者自行配置
        insert(&root, &newnode, &values[i], compareInt);
    }

    // 搜尋測試
    int key = 30;
    node* found = search(root, &key, compareInt);
    if (found) printf("Found: %d\n", *(int*)found->data);
    else printf("Not found\n");

    // 取得最小、最大值
    printf("Leftmost: %d\n", *(int*)leftmost(root)->data);
    printf("Rightmost: %d\n", *(int*)rightmost(root)->data);

    // 取得前驅與後繼
    node* pred = getPred(root, &key, compareInt);
    if (pred) printf("Pred of %d: %d\n", key, *(int*)pred->data);

    node* succ = getSucc(root, &key, compareInt);
    if (succ) printf("Succ of %d: %d\n", key, *(int*)succ->data);

    // 🧩 刪除節點測試（新增）
    int delKey = 30;
    node* deleted = deleteNode(&root, &delKey, compareInt);
    if (deleted) free(deleted); // 主程式釋放記憶體
    else printf("Key %d not found for deletion\n", delKey);

    // 刪除後再測試搜尋
    found = search(root, &delKey, compareInt);
    if (found) printf("After deletion, still found %d\n", *(int*)found->data);
    else printf("%d successfully deleted\n", delKey);

    return 0;
}
