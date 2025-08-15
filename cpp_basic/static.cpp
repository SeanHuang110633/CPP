#include <iostream>
// 跟java差不多
class Person {
    public : 
        // 類內聲明
        static int a;
    
    private:
        // 類內聲明
        static int b;
};

// 類外初始化
int Person::a = 100;
int Person::b = 200;

int main(){
    // 可以直接用
    std::cout << Person::a << std :: endl; 

    // private不行
    // std::cout << Person::b << std :: endl; 
}