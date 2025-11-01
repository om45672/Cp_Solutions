#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

// Aliases
using ll = int;
using vi = vector<int>;

// Fast I/O
void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

// DSU
struct DSU {
    int n;
    vector<int> p, r;
    DSU(int n=0){ init(n); }
    void init(int _n){ n=_n; p.resize(n+1); r.assign(n+1,0); for(int i=1;i<=n;++i) p[i]=i; }
    int find(int x){ return p[x]==x?x:p[x]=find(p[x]); }
    bool unite(int a,int b){
        a=find(a); b=find(b);
        if(a==b) return false;
        if(r[a]<r[b]) swap(a,b);
        p[b]=a;
        if(r[a]==r[b]) r[a]++;
        return true;
    }
};

void solve() {
    int n; 
    cin>>n;
    map<int, vector<int>> mp;

    for(int i=1;i<=n;++i){
        int m; cin>>m;
        for(int j=0;j<m;++j){
            int num; cin>>num;
            mp[num].push_back(i);
        }
    }

    DSU dsu(n);
    vector<tuple<int,int,int>> ans;
    for(auto &it : mp){
        int num = it.first;
        vector<int> &occ = it.second;
        if(occ.size() < 2) continue;
        int base = occ[0];
        for(size_t k = 1; k < occ.size(); ++k){
            int who = occ[k];
            if((int)ans.size() == n-1) break;
            if(dsu.unite(base, who)){
                ans.emplace_back(base, who, num);
            }
        }
        if((int)ans.size() == n-1) break;
    }

    if((int)ans.size() != n-1){
        cout << "impossible\n";
        return;
    }

    for(auto &t : ans){
        int a,b; int r;
        tie(a,b,r) = t;
        cout << a << " " << b << " " << r << "\n";
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}
