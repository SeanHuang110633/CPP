#include <iostream>
using namespace std;
class Person {
    public:
       int m_age;
       int* m_height;

       Person (){
        cout << "no arg !!" << endl;
       }

       // 這會在heap開一個m_height空間，會有釋放的問題
       Person(int age, int height){
        cout << "args !!!!!" << endl;
        m_age = age;
        m_height = new int(height);
       }

       // 使用自訂義的拷貝構造器，默認提供的只是淺拷貝，可能會導致重複釋放記憶體，詳情看影片
       Person(const Person &p){
        cout << "my copy !!!!!" <<endl; 
        m_age = p.m_age;
        // 這樣會再開一個空間給新複製出來的物件
        m_height = new int(*p.m_height);
       }

       // 釋放的時候要記得自己在heap中開的東西
       ~Person(){
        cout << "deconstructor !!!!!" << endl;
        if(m_height != NULL){
            // 手動釋放
            delete m_height;
            // 避免野指針
            m_height = NULL;
        }
       }
};

int main(){
    Person p1(19,180);
    Person p2(p1);

    // 不一樣的兩個身高
    cout << &p1.m_height <<endl;
    cout << &p2.m_height <<endl;

}