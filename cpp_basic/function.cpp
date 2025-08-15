#include <iostream>
using namespace std;

// 聲明可以多次 雖然沒必要
// 前面有聲明的話函數定義就可以寫在main後面
// 函數定義只能一次
void swap(int num1, int num2);
void swap(int num1, int num2);
void swap(int num1, int num2);


// num1 num2是兩個與ab不同的獨立記憶體空間，ab值會傳遞給num1 num2
void swap (int num1, int num2) {
    int temp = num1;
    num1 = num2;
    num2 = temp;
    cout << "inside : " << num1 << endl;
    cout << "inside : " << num2 << endl;
}

int main(){
    int a = 10;
    int b = 20;
    swap(a,b);
    cout << "outside : " << a << endl;
    cout << "outside : " << b << endl;
    return 0;
}


