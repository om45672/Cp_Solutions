#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

#include <vector>
#include <iostream>
using namespace std;


class Seg{
    vector<int> tree;
    vector<int> lazy;
    vector<int> arr;
    int size;

    

    //here idx represents idx in tree and l and r represent idx in orig arr
    void buildTree(int idx, int l, int r){
        if(l == r) tree[idx] = arr[l];
        else{
            int mid = (l + r) / 2;
            buildTree(2 * idx + 1, l, mid);
            buildTree(2 * idx + 2, mid + 1, r);
            tree[idx] = __gcd(tree[2* idx + 1] , tree[2 * idx + 2]);
        }
    }

    void push(int idx, int l, int r) {
        if (lazy[idx] != 0) {
            tree[idx] += (r - l + 1) * lazy[idx];
            if (l != r) {
                lazy[2 * idx + 1] += lazy[idx];
                lazy[2 * idx + 2] += lazy[idx];
            }
            lazy[idx] = 0;
        }
    }

    //low and high represent idx in arr from which sum is req
    int queryUtil(int idx, int l, int r, int low, int high) {
        push(idx, l, r);

        if (r < low || l > high) return 0;
        if (low <= l && r <= high) return tree[idx];

        int mid = (l + r) / 2;
        return __gcd(queryUtil(2 * idx + 1, l, mid, low, high) , queryUtil(2 * idx + 2, mid + 1, r, low, high));
    }

    //point updates
    void updateUtil(int idx, int l, int r, int updateIdx, int newVal){
        push(idx, l, r);

        if(l == r) tree[idx] = newVal;//leaf
        else if(l <= updateIdx && updateIdx <= r){//contained
            int mid = (l + r) / 2;
            if(updateIdx <= mid) updateUtil(idx * 2 + 1, l, mid, updateIdx, newVal);
            else updateUtil(idx * 2 + 2, mid + 1, r, updateIdx, newVal);

            tree[idx] = __gcd(tree[2 * idx + 1] , tree[2 * idx + 2]);
        } 
    }

    void rangeUpdateUtil(int idx, int l, int r, int low, int high, int val){
        push(idx, l, r);

        if(l > high || r < low) return;
        if(low <= l && r <= high){
            lazy[idx] += val;
            push(idx, l, r);
        }
        else{
            int mid = (l + r) / 2;
            rangeUpdateUtil(2 * idx + 1, l, mid, low, high, val);
            rangeUpdateUtil(2 * idx + 2, mid + 1, r, low, high, val);
            tree[idx] = tree[2 * idx + 1] + tree[2 * idx + 2];
        }
    }
public:

    Seg(vector<int>& arr){
        this->arr = arr;
        size = arr.size();
        tree.resize(4*size, 0);
        lazy.resize(4*size, 0);
        buildTree(0, 0, size - 1);
    }

    int query(int low, int high){
        return queryUtil(0, 0, size - 1, low, high);
    }

    void update(int updateIdx, int newVal){
        updateUtil(0, 0, size - 1, updateIdx, newVal);  
    }
    //val is treated as += val
    void rangeUpdate(int low, int high, int val){
        rangeUpdateUtil(0, 0, size - 1, low, high, val);
    }
};


void solve() {
    int n; cin >> n;
    vector<int> arr(n, 0);
    for(int i = 0; i < n; i++) cin >> arr[i];
    Seg sg(arr);
    int count = 0;
    for(int i = 0; i < n - 1; i++){
        count += min(sg.query(0, i) , sg.query(i, n - 1));
    }  
    cout << count << '\n';
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}