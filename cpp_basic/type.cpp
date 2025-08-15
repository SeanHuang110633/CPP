#include <iostream>
#include <string>

/*
auto x = 42;           // int
auto y = 3.14;         // double
auto name = "Sean";    // const char* (不是 string!)
*/


// 寫一個程式，請使用者輸入姓名與年齡，輸出歡迎訊息，例如："Hello, Sean. You are 27 years old."
// int main() {
//     std::string name;
//     int age;
//     std::cout << "your name :";
//     std::cin >> name;
//     std::cout << "your age : " ;
//     std::cin >> age;

//     std::cout << "your name: " << name << ",your age: " <<  age; 
//     return 0;
// }



int main (){

    std::string name;
    int r;
    const float pi = 3.14;
    std::cout << "name plz : ";
    std::getline(std::cin,name);
    std::cout << "pi plz : ";
    std::cin >> r;

    std::cout << r*r*pi << std::endl;

    return 0;
}