#include <iostream>
#include <vector>
#include <optional>

using namespace std;
/**
 * 問題
 * 
 * <<size_t>>
 * size_t 是 C/C++ 裡面用來表示物件大小或容器長度的「無號整數」（unsigned integer）型別。
 * 它定義在 <cstddef>（或 <stddef.h>）裡，通常在 64 位元平台上就是 unsigned long（64 bit），在 32 位元平台上是 unsigned int（32 bit）。
 * 用它來做索引、計數最安全，因為它永遠不會是負的，而且能保證能表示該平台最大可能的物件尺寸。
 * 
 * <<_變數命名的>>
 * 在 C++ 社群裡，很多人習慣用 _member 或 m_member 來標示「這個變數是類別的成員，而且通常是 private」
 * 注意：不要用兩個底線或底線開頭再接大寫字母（像 __Foo 或 _Foo），那會跟語言實作保留字衝突。
 * 
 * optional<int> 是什麼？
 * 用來包一個「可能有值、也可能沒值」的物件
 * 
 */

class SegmentTree{
public:
    SegmentTree(const vector<int>& data) : _n(data.size()){
        _tree.resize(4 * _n);
        build(0, _n-1, data, 1);
    }

    size_t getSize() const {
        return _n;
    }

    int querySum(size_t l, size_t r) {
        if (l > r || r >= _n) return 0;
        return querySum(0, _n - 1, l, r, 1);
    }

    void update(size_t idx, int value) {
        if (idx >= _n) return;
        update(0, _n - 1, idx, value, 1);
    }

    void range_add(size_t l, size_t r, int value) {
        if (l > r || r >= _n) return;
        range_add(0, _n - 1, l, r, 1, value);
    }

    void range_set(size_t l, size_t r, int value) {
        if (l > r || r >= _n) return;
        range_set(0, _n - 1, l, r, 1, value);
    }

private:
    struct Node{
        int val;
        int lazyAdd;
        optional<int> lazySet;
        Node() : val(0), lazyAdd(0), lazySet(nullopt){}
        Node(int value) : val(value), lazyAdd (0), lazySet(nullopt){}
    };
    size_t _n;
    vector<Node> _tree;

    
    void push(size_t l, size_t r, size_t treeIdx) {
        Node &node = _tree[treeIdx];
        if (l == r) return;
        size_t mid = (l + r) / 2;
        auto apply = [&](size_t childIdx, size_t cl, size_t cr) {
            Node &child = _tree[childIdx];
            if (node.lazySet.has_value()) {
                child.lazySet = node.lazySet;
                child.lazyAdd = 0;
                child.val = (cr - cl + 1) * node.lazySet.value();
            }
            if (node.lazyAdd != 0) {
                if (child.lazySet.has_value()) {
                    child.lazySet = child.lazySet.value() + node.lazyAdd;
                    child.val = (cr - cl + 1) * child.lazySet.value();
                } else {
                    child.lazyAdd += node.lazyAdd;
                    child.val += (cr - cl + 1) * node.lazyAdd;
                }
            }
        };
        apply(treeIdx * 2, l, mid);
        apply(treeIdx * 2 + 1, mid + 1, r);
        node.lazySet = std::nullopt;
        node.lazyAdd = 0;
    }

    void pull(size_t treeIdx) {
        _tree[treeIdx].val = _tree[treeIdx * 2].val + _tree[treeIdx * 2 + 1].val;
    }

    void build(size_t l, size_t r, const vector<int> &data, size_t treeIdx){
        if(l == r){
            _tree[treeIdx] = Node(data[l]);
        }else{
            size_t mid = (l+r)/2;
            build(l,mid,data,treeIdx*2);
            build(mid+1,r,data,treeIdx*2+1);
            pull(treeIdx);
        }
    }

    int querySum(size_t l, size_t r, size_t ql, size_t qr, size_t treeIdx) {
        push(l, r, treeIdx);
        if (ql > r || l > qr) return 0;
        if (ql <= l && r <= qr) {
            return _tree[treeIdx].val;
        }
        size_t mid = (l + r) / 2;
        int leftSum = querySum(l, mid, ql, qr, treeIdx * 2);
        int rightSum = querySum(mid + 1, r, ql, qr, treeIdx * 2 + 1);
        return leftSum + rightSum;
    }

    void range_add(size_t l, size_t r, size_t ql, size_t qr, size_t treeIdx, int value) {
        push(l, r, treeIdx);
        if (ql > r || l > qr) return;
        if (ql <= l && r <= qr) {
            Node &node = _tree[treeIdx];
            if (node.lazySet.has_value()) {
                node.lazySet = node.lazySet.value() + value;
                node.val = (r - l + 1) * node.lazySet.value();
            } else {
                node.lazyAdd += value;
                node.val += (r - l + 1) * value;
            }
            return;
        }
        size_t mid = (l + r) / 2;
        range_add(l, mid, ql, qr, treeIdx * 2, value);
        range_add(mid + 1, r, ql, qr, treeIdx * 2 + 1, value);
        pull(treeIdx);
    }

    void range_set(size_t l, size_t r, size_t ql, size_t qr, size_t treeIdx, int value) {
        push(l, r, treeIdx);
        if (ql > r || l > qr) return;
        if (ql <= l && r <= qr) {
            Node &node = _tree[treeIdx];
            node.lazySet = value;
            node.lazyAdd = 0;
            node.val = (r - l + 1) * value;
            return;
        }
        size_t mid = (l + r) / 2;
        range_set(l, mid, ql, qr, treeIdx * 2, value);
        range_set(mid + 1, r, ql, qr, treeIdx * 2 + 1, value);
        pull(treeIdx);
    }

    void update(size_t l, size_t r, size_t idx, int value, size_t treeIdx) {
        if (l == r) {
            _tree[treeIdx].val = value;
        } else {
            size_t mid = (l + r) / 2;
            if (idx <= mid)
                update(l, mid, idx, value, treeIdx * 2);
            else
                update(mid + 1, r, idx, value, treeIdx * 2 + 1);
            _tree[treeIdx].val = _tree[treeIdx * 2].val + _tree[treeIdx * 2 + 1].val;
        }
    }
};

