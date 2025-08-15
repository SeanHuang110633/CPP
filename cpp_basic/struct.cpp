#include <iostream>
#include <string>


struct Person {
    std::string name;
    int age;
};

//3 這種不常用
struct Man {
    std::string name;
    int age;
}m1;


/* 結構體傳參 : 
1. 值傳遞 & 地址傳遞 : 值傳遞一樣不能修改原始值，懶的寫具體操作了
2. const的使用場景
補充 : 通常會傳地址，不能都用值傳遞，每調用一次方法都要開新空間給參數，會浪費。
*/
void print(const Person *p){
    // 這可以保護數據
    // p->name = "不能改啊"
}


int main(){

    // 創建方式
    // 1
    struct Person sean;
    sean.name = "Sean";
    sean.age = 27;

    
    // 2
    // 創建可以不用struct,但定義時必須寫
    Person grece = {"Grace",19};

    //3第三種不常用
    m1.name = "Man";
    m1.age = 20;

    // 結構體指針
    // -> 是 (*p).member 的語法糖
    Person *p = &sean;
    p->name = "Sean2";
    p->age = 29;
    std::cout << p->name << std::endl;


    return 0;
}