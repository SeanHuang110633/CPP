#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <deque>



using namespace std;


class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<int> ans;

        vector<node> courses;
        courses.reserve(numCourses);
        for(int i=0; i<numCourses; i++){
            courses.emplace_back(i);
        }

        for(vector<int>& p : prerequisites){
            node& pre = courses[p[1]];
            node& pos = courses[p[0]];
            
            pre.out.insert(&pos);
            pos.in.insert(&pre);
        }

        deque<node*> q;
        for(node& n : courses){
            if(n.in.empty()){
                q.push_back(&n);
            }
        }

        while(!q.empty()){
            node* cur = q.front();
            q.pop_front();
            ans.push_back(cur->id);
            for(node* n : cur->out){
                n->in.erase(cur);
                if(n->in.empty()) q.push_back(n);
            }
        }

        if(ans.size() != numCourses) return {};
        
        return ans;
        
    }
private:
    struct node{
        int id;
        set<node*> out;
        set<node*> in;
        // node() : id(-1) {}
        node(int val) : id(val){}
    };
};

