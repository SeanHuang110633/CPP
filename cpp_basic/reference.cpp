#include <iostream>
using namespace std;

// 參數: 可以跟變數取同名沒關係
void swap(int &a, int &b){
    int temp = a;
    a = b;
    b =temp;
}

int& test(){
    // 局部變數會釋放所以用靜態
    static int a = 10;
    cout << &a << endl;
    return a;
}

int main(){
    int a = 10;
    int b = 20;
    
    // 取別名的意思，會共用記憶體
    // 本質是 : int* const x = a (指針常量所以不能改指向)
    int &x = a;
    cout << x << endl; // 會印出10 發現x是引用，會幫忙做 *x，
    // 不能用同一個別名再去給別的人，本質是指針常量
    // &x = b;

    // 會印出一樣的地址
    cout << &x << endl;
    cout << &a << endl;
    

    // 可以改變實參
    swap(a,b);
    cout << a << endl;
    cout << b << endl;

    // 接收的返回值是引用
    // 要用&res接才會接到同一個東西，不然就是傳遞值而已
    int &res = test();
    int res1 = test();
    cout << &res << endl;
    cout << &res1 << endl;

    cout << res << endl; // 10
    test() = 1000;
    cout << res << endl; // 1000


    // 不行這樣 : 引用要指向一個記憶體空間，10只是字面量。
    // int &r = 10;
    // 這樣可以，底層是 int temp =10 ; int &r = temp
    const int &r = 10;
    // 不能改
    // r= 20;
}