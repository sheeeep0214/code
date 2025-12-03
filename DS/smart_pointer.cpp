#include <iostream>
#include <memory>
using namespace std;

int main() {
    unique_ptr<int> p1(new int(42));  // 建立 unique_ptr

    cout << "p1 指向的值: " << *p1 << endl;

    // unique_ptr 不能複製
    // unique_ptr<int> p2 = p1; // 錯誤！

    // 但可以轉移所有權 
    unique_ptr<int> p2 = move(p1);

    if (!p1)
        cout << "p1 已經失去所有權" << endl;

    cout << "p2 指向的值: " << *p2 << endl;

    return 0; // 自動釋放記憶體
}
