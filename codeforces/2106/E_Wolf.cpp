#include <bits/stdc++.h>
using namespace std;
#define int long long

struct Query {
    int l, r, k, idx;
};

int block;
bool cmp(const Query& a, const Query& b) {
    int block_a = a.l / block;
    int block_b = b.l / block;
    if (block_a != block_b) return block_a < block_b;
    return a.r < b.r;
}

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while(t--){
        int n, q;
        cin >> n >> q;
        block = sqrt(n);
    
        vector<int> a(n);
        vector<int> pos(n + 1);
        for(int i = 0; i < n; i++){
            cin >> a[i];
            pos[a[i]] = i;
        }
    
        vector<Query> queries(q);
        for(int i = 0; i < q; i++){
            int l, r, k;
            cin >> l >> r >> k;
            queries[i] = {l-1, r-1, k, i};
        }
        vector<int> results(q);
    
        for(auto &qq : queries){
            int l = qq.l, r = qq.r, k = qq.k, id = qq.idx;
            int pk = pos[k];

            if(pk < l || pk > r){
                results[id] = -1;
                continue;
            }
    
            int s_wrong = 0, g_wrong = 0;
            int s_needed = 0, g_needed = 0;
            int L = l, R = r;
            while(L <= R){
                int m = (L + R) >> 1;
                if(m == pk) break;
                if(m < pk){
                    s_needed++;
                    if(a[m] > k) s_wrong++;
                    L = m + 1;
                } else {
                    g_needed++;
                    if(a[m] < k) g_wrong++;
                    R = m - 1;
                }
            }
            if(s_needed > (k - 1) || g_needed > (n - k)) {
                results[id] = -1;
            } else {
                results[id] = 2*max(s_wrong, g_wrong);
            }
        }
        
        for(int i = 0; i < q; i++){
            cout << results[i] <<" ";
        }
        cout << endl;
    }
    return 0;
}