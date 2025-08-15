#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    struct comp{
        bool operator()(int a, int b){
            return a<=b;
        }
    };
    // size k minheap to down the complexity to nlogk
    int findKthLargest(vector<int>& nums, int k) {
        priority_queue<int,vector<int>,greater<int>> minHeap;
        for(int i=0; i<k; i++){
            minHeap.push(nums[i]);
        }

        for(int i=k; i<nums.size();i++){
            if(nums[i] > minHeap.top()){
                minHeap.pop();
                minHeap.push(nums[i]);
            }
        }

        return minHeap.top();
    }
};

int main(){
    vector<int> arr ={3,2,3,1,2,4,5,5,6};
    Solution s;
    int ans = s.findKthLargest(arr,2);
    cout << ans << '\n';
    return 0;
}