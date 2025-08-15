#include <iostream>
using namespace std;
int arr[2005];
int main(){
    // element nums of arr
    int n;
    cin >> n ;
    // initialize the arr
    for (int i = 0; i<n ;i++){
        cin >> arr[i];
    }

    // early stop
    bool isSwap= false; 
    // bubble sort
    for(int i = 0; i < n-1 ; i++){
        for(int j = 0; j < n-1-i; j++){
            if(arr[j] < arr[j+1]){
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
                isSwap = true;
            }
        }
        if (!isSwap){
            break;
        }
    }

    for(int i = 0; i < n; i++){
        cout << arr[i] << " " ;
    }
     
    return 0;
}