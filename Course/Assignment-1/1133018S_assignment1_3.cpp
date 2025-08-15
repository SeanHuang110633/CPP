#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v): val(v), next(nullptr) {}
};

// 自訂環狀鏈表
struct CircularList{
    
    Node* head;
    Node* tail;
    
    CircularList() : head(nullptr), tail(nullptr) {}

    void add_last(int val) {
        Node* node = new Node(val);
        if (!head) {
            head = tail = node;
            node->next = node;
        } else {
            tail->next = node;
            node->next = head;
            tail = node;
        }
    }
};



int main(){
  ios::sync_with_stdio(0);
  cin.tie(0);

  int n;
  cin >> n;

  if(n <= 0){
    return 0;
  }

  list<int> l;

  // create and initialize the list
  for(int i =1; i<= n; i++){
    l.push_back(i);
  }

  auto curr = l.begin();
  while(l.size()>0 ){
    
    curr++;
    if(curr == l.end()){
      curr = l.begin();
    }
    cout << *curr << " ";

    curr = l.erase(curr);
    if(curr == l.end()){
      curr = l.begin();
    }
  }

  return 0;
}