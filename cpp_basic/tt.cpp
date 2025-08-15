#include <iostream>

class P{
    public:
        int age;
        
        void good(){
            std::cout << "yes...." << std::endl;
        }

        void bad(){
            std::cout << age << std::endl;
        }
};

int main(){
    P* p = nullptr;

    p->good();
    p->bad();
}