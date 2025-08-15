#include <iostream>

int main(){
    // 這裡 name 指向的 "Sean" 是放在唯讀區域，不能修改！否則會 Segmentation fault（段錯誤）。
    const char* chars = "SeanisSean";
    
    for(int i =0 ; i<10; i++){
        std::cout << chars[i] << std::endl;
    }

    return 0;
}