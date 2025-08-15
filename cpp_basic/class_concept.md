# 成員

---

## 靜態成員

靜態成員是指在成員變數或成員函式前加上關鍵字 `static`，稱為靜態成員。

靜態成員分為：

### 🔹 靜態成員變數

- 所有物件共用一份資料
- 在編譯階段分配記憶體
- 類別內宣告，類別外初始化

```cpp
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
```

---

### 🔹 靜態成員函式

- 所有物件共用一個函式
- 靜態成員函式只能訪問靜態成員變數

## 屬性與函數是分開放的

```cpp
class Person{
    public:
        // 這個會放在對象中
        int age;

        // 這些都不放在對象中
        void f(){}
        static int weight;
        static void f2(){}
}
int main(){
    Person p;
    sizeof(p) // 大小是4 bytes
}
// 如果是空的class就是1bytes, 即使空的class造出的物件裡沒有東西，還是要給人家一個空間啊。
```

---

## this 指標概念

🔹 當形參和成員變數同名時，可用 this 指標來區分
🔹 在類別的非靜態成員函式中，若需回傳當前物件本身，可使用 return \*this (可以用來當作鏈式調用)

```cpp
class Person {
    public:
        int age;

        // 第一種用法
        Person(int age){
            this->age = age;
        }

        Person& addAge(){
            this -> age +=10;
            return *this;
        }
};

int main(){
    Person p(10);
    p.addAge().addAge();
    std::cout << p.age << std::endl; // 30
}
```

## 空指針可以訪問成員函數

```cpp
//
class P{
    public:
        int age;

        void good(){
            std::cout << "yes...." << std::endl;
        }

        void bad(){
            // 這個age是this->age，所以會錯
            std::cout << age << std::endl;
        }
};

int main(){
    P* p = nullptr;

    // 可以成功
    p->good();
    // 會失敗
    p->bad();
}
```

---

## 使用 `const` 修飾成員函式

### 🔹 常函式（const 成員函式）

- 成員函式定義後加上 `const`，我們稱這個函式為「常函式」
- 常函式內**不能修改成員變數**
- 若成員變數聲明時加上關鍵字 `mutable`，則**可在常函式中修改**

---

### 🔹 常對象（const 物件）

- 對象在定義時若加上 `const` 修飾，則為「常對象」
- 常對象**只能呼叫常函式**，因為一般的函式可以修改普通變數，但「常對象」式所有屬性(除非加 mutable)式不能修改的，所以直接禁止調用一般的函式。

---

### 🧠 延伸補充範例

```cpp
class Demo {
public:
    int x;
    mutable int y; // 可變成員

    void normal() {
        x = 10; // ✅ 可以修改
    }

    // this 指標的本質是「指標常量」：指標本身的指向不能改變
    // 在成員函式後加上 const，修飾的是 this 指標，讓它指向的內容也不可更改
    // void show() const 等價於把Demo* const this變成：const Demo* const this;

    void show() const {
        // x = 10; ❌ 錯誤：不能修改
        y = 20;  // ✅ 可以修改，因為是 mutable
    }
};

int main() {
    const Demo d;
    d.show();     // ✅ 可以呼叫常函式
    // d.normal(); // ❌ 錯誤：不能呼叫非 const 函式
}
```
