/* bst.c - 簡單BST (C) */                         // 1. 檔案註解：說明此檔案用途（人類閱讀用）
#include <stdio.h>                                 // 2. 引入標準輸入輸出函式庫（printf 等）
#include <stdlib.h>                                // 3. 引入標準函式庫（malloc, free, exit, perror 等）

typedef struct Node {                               // 4. 開始定義一個節點結構（typedef 讓後面可以直接用 Node）
    int key;                                       // 5. 節點的資料欄位：這裡是一個整數 key
    struct Node *left, *right;                     // 6. 左子節點與右子節點的指標（指向同樣型態 struct Node）
} Node;                                            // 7. 結束 typedef，現在可以用 "Node" 當型別名稱

Node* createNode(int key) {                        // 8. 宣告 createNode 函式：建立並回傳一個新節點（回傳型別 Node*）
    Node* n = (Node*)malloc(sizeof(Node));         // 9. 用 malloc 分配足夠的記憶體給一個 Node，並把結果放到 n（注意：在 C 中不一定需要 cast）
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); } // 10. 檢查 malloc 是否回傳 NULL（分配失敗），若失敗印錯誤並結束程式
    n->key = key; n->left = n->right = NULL;       // 11. 初始化新節點：把 key 設定好，左右子樹設為 NULL（表示目前沒有子節點）
    return n;                                      // 12. 回傳新節點的指標
}

/* 插入，遞迴版 */                                 // 13. 註解：說明下面是插入的遞迴實作
Node* insertNode(Node* root, int key) {            // 14. insertNode：將 key 插入以 root 為根的樹，回傳（可能更新後的）根節點
    if (!root) return createNode(key);             // 15. 基底情況：若 root 為 NULL（空樹），建立一個新節點並回傳它（成為新的子樹）
    if (key < root->key) root->left = insertNode(root->left, key); // 16. 如果 key 小，遞迴插入到左子樹，並把可能改變過的左指標接回 root->left
    else if (key > root->key) root->right = insertNode(root->right, key); // 17. 如果 key 大，遞迴插入到右子樹
    return root;                                   // 18. 回傳此子樹的根（若沒有改變根就還是原來的 root）
}

/* 搜尋，遞迴 */                                   // 19. 註解：搜尋函式
Node* searchNode(Node* root, int key) {            // 20. searchNode：在以 root 為根的樹中搜尋 key（回傳找到的節點指標或 NULL）
    if (!root || root->key == key) return root;    // 21. 基底情況：若 root 為 NULL（沒找到）或剛好 root 的 key 等於要找的 key，直接回傳 root
    if (key < root->key) return searchNode(root->left, key); // 22. 若要找的 key 比 root 小，往左子樹搜尋
    return searchNode(root->right, key);           // 23. 否則往右子樹搜尋
}

/* 找子樹最小值（最左） */                         // 24. 註解：找到子樹中最小 key 的節點（最左節點）
Node* minValueNode(Node* node) {                   // 25. minValueNode：回傳以 node 為根的子樹中 key 最小的節點
    Node* cur = node;                              // 26. 用 cur 作為迭代指標從 node 開始
    while (cur && cur->left) cur = cur->left;      // 27. 一直往左子節點走，直到沒有左子節點為止（最左就是最小）
    return cur;                                    // 28. 回傳最左節點（可能為 NULL，如果輸入 node 為 NULL）
}

/* 刪除節點（處理三種情況） */                      // 29. 註解：刪除節點的實作（包含三種情況）
Node* deleteNode(Node* root, int key) {            // 30. deleteNode：在以 root 為根的樹中刪除 key，回傳可能更新後的根
    if (!root) return root;                        // 31. 若 root 為 NULL（空樹或未找到），直接回傳 NULL（或原來的 root）
    if (key < root->key) root->left = deleteNode(root->left, key); // 32. 若 key 小於 root，遞迴到左子樹刪除
    else if (key > root->key) root->right = deleteNode(root->right, key); // 33. 若 key 大於 root，遞迴到右子樹刪除
    else {                                         // 34. 否則（key == root->key）——找到了要刪的節點，處理三種情況：
        if (!root->left) {                         // 35. 情況 1 或 2（沒有左子樹）：要回傳右子樹（可能為 NULL）
            Node* tmp = root->right;               // 36. 暫存右子樹指標
            free(root);                             // 37. 釋放目前節點的記憶體（因為要刪掉它）
            return tmp;                             // 38. 回傳右子樹取代原來的位置
        } else if (!root->right) {                  // 39. 情況 2（沒有右子樹，但有左子樹）：回傳左子樹
            Node* tmp = root->left;                 // 40. 暫存左子樹指標
            free(root);                             // 41. 釋放目前節點
            return tmp;                             // 42. 回傳左子樹取代原來的位置
        }
        Node* tmp = minValueNode(root->right);      // 43. 情況 3（有兩個子節點）：找到右子樹中的最小節點（後繼）
        root->key = tmp->key;                       // 44. 用後繼的 key 覆蓋目前節點（保留節點本身位置）
        root->right = deleteNode(root->right, tmp->key); // 45. 在右子樹刪除那個後繼節點（避免重複）
    }
    return root;                                   // 46. 回傳（可能更新過的）根節點
}

/* 中序走訪（檢查 BST 正確性）*/                   // 47. 註解：中序走訪（In-order）
void inorder(Node* root) {                         // 48. inorder：列印以 root 為根的樹的中序結果
    if (!root) return;                             // 49. 若 root 為 NULL，直接返回（遞迴基底）
    inorder(root->left);                           // 50. 先遞迴列印左子樹（左）
    printf("%d ", root->key);                      // 51. 再印出 root 的 key（中）
    inorder(root->right);                          // 52. 最後遞迴列印右子樹（右）
}

void freeTree(Node* root) {                        // 53. freeTree：釋放整棵樹（用後序）
    if (!root) return;                             // 54. 若 NULL 就返回（基底）
    freeTree(root->left);                          // 55. 先釋放左子樹
    freeTree(root->right);                         // 56. 再釋放右子樹
    free(root);                                    // 57. 最後釋放自己
}

/* 簡單的側向印出樹（debug 用）*/                    // 58. 註解：列印樹形（橫向顯示，方便 debug）
void printTree(Node* root, int depth) {            // 59. printTree：以 depth 表示縮排深度，側向印出整顆樹
    if (!root) return;                             // 60. 基底：節點為 NULL 則返回
    printTree(root->right, depth+1);               // 61. 先遞迴印右子樹（這會把右子樹印在上面）
    for (int i=0;i<depth;i++) putchar(' ');        // 62. 印出 depth 個空白作為縮排（視覺化深度）
    printf("%d\n", root->key);                     // 63. 印出當前節點的 key，並換行
    printTree(root->left, depth+1);                // 64. 最後印左子樹（在下方）
}

int main(void) {                                   // 65. main：程式進入點
    Node* root = NULL;                             // 66. 初始化根為 NULL（空樹開始）
    int vals[] = {50,30,20,40,70,60,80};           // 67. 建立一個陣列，範例用的要插入的值
    for (int i=0;i<7;i++) root = insertNode(root, vals[i]); // 68. 迴圈把陣列中的值依序插入樹中（回傳可能更新後的 root）

    printf("In-order: ");                          // 69. 印出標題文字
    inorder(root); printf("\n\n");                 // 70. 呼叫 inorder 列印中序（應會是排序的順序），再換兩行

    printf("Tree (sideways):\n");                  // 71. 印出另一個標題
    printTree(root, 0);                            // 72. 用 printTree 印出整棵樹（深度 0 起始）

    root = deleteNode(root, 50); // 刪除 root 範例 // 73. 呼叫 deleteNode 刪掉 key = 50（這可能會改變 root，所以要把結果重新指派回 root）
    printf("\nAfter deleting 50, inorder: ");     // 74. 印出刪除後的說明字串
    inorder(root); printf("\n");                   // 75. 列印刪除後的中序結果並換行

    freeTree(root);                                // 76. 釋放整棵樹以回收記憶體（避免記憶體洩漏）
    return 0;                                      // 77. main 結束，回傳 0 給作業系統表示成功
}
