#include <iostream>
using namespace std;
template<typename T>
class Vector{
    private:
        T* arr;
        int capacity;
        int size;
    public:
        Vector():arr(NULL),capacity(0),size(0){}
        Vector(int cap):capacity(cap),size(0){
            arr = new T[cap];
        }
        ~Vector(){
            delete[] arr;
        }
        void push_back(T val){
            if(size==capacity){
                if(capacity==0) capacity=1;
                else capacity*=2;
                T* newArr = new T[capacity];
                for(int i=0;i<size;i++){
                    newArr[i]=arr[i];
                }
                delete[] arr;
                arr=newArr;
            }
            arr[size]=val;
            size++;  
        }
        T& operator[](int index) {return arr[index];}
};
int main() {
    Vector<int> vec(0);
    for(int i=0;i<10;i++) vec.push_back(i);
    for(int i=0;i<10;i++) cout<<vec[i]<<" ";
    return 0;
}