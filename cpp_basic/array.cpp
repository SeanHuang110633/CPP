# include <iostream>

using namespace std;

// 練習指針與數組的應用
void bubbleSort(int* arr, int len);

int main(){
    // three ways to ccreate an array
    // 1.
    int arr1[10];
    
    // 2.
    int arr2[] = {1,2,3,4};

    // 3.
    int arr3[4] = {1,2,3,4};

    // cout << "array address : " << arr1 << endl;
    // cout << "array address : " << &arr1 << endl;
    // cout << "array2 firstelement value : " << arr2[0] << endl;
    // cout << "array2 first element address : " << &arr2[0] << endl;
    // cout << "array first second element address : " << &arr2[0]+1 << endl;
    // cout << "array first second element address : " << &arr2[1] << endl;
    cout << "array2 address : " << arr2 << endl;
    cout << "array2 address : " << (arr2+1) << endl;
    cout << "array2 second element address : " << &arr2 + 1 << endl;


    // array name is constant could not be changed
    // arr3 = 100;

    // matrix
    int m0[2][3];
    int m1[2][3] = {{1,2,3},{1,2,3}};
    int m3[2][3] = {1,2,3,1,2,3};
    // 可以自己推斷，如果反過來不能推斷
    int m2[][3] = {{1,2,3},{1,2,3}};


}

void bubbleSort(int* arr, int len){
    
    int *p  = arr;
    bool swap = false;
    for (int i = 0; i < len-1; i++)
    {
        for (int j = 0; i < len - 1 - i; i++)
        {
            if(*p > *(p+1)){
                int temp = *p;
                *p = *(p+1);
                *(p+1) = temp;  
                swap = true;
            }
            p++;
        }
        if (!swap) break;
    }
}