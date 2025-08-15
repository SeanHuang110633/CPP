/*
編譯 : g++ -c main.cpp -o main.o   編譯成 .o 物件檔
連結 : g++ main.o -o main 可執行檔 (ELF/PE)
一次到位：g++ main.cpp -o main

選擇語言版本 -std=c++23
g++ -std=c++17 main.cpp -o main
*/
// .\main exe



#include <iostream>

/*
不建議用using namespace std;
因為 std 裡有幾百幾千個東西，
當你 using namespace std; 的時候
就像是打開水龍頭直接把這些東西全都倒進來

✅「如果只寫在某個方法或檔案中，就只會影響該作用域。」
✅「但如果用在 .h 標頭檔中，因為別的檔案會 #include 它，那些檔案也會自動被影響。」
*/

int main(){
    using namespace std;
    cout << "Hello FUCK" << endl;
    return 0;
}