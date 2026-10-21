#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
#define vf views::filter
const int MOD = 1e9 + 7;
const int mod = 998244353;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << '\n'; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
struct DSU{
    vi par,size;
    DSU(int n): par(n,0),size(n,1){
        iota(all(par),0);
    }
    int find(int x){
        return x==par[x]?x:par[x]=find(par[x]);
    }
    void merge(int u,int v){
        u = find(u),v=find(v);
        if(u==v) return ;
        if(size[v]>size[u]) swap(u,v);
        par[v] = u;
        size[u]+=size[v];
    }
    int get(int x){
        return size[find(x)];
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vector<array<int,3>> edges(n-1);
    for(auto& [wt,u,v]: edges) cin>>u>>v>>wt;
    sort(rall(edges));
    vector<pair<int,int>> q;
    fr(i,m){
        int t; cin>>t; q.pb({t,i});
    }
    vi ans(m,0);
    sort(all(q));
    DSU dsu(n+1);
    int res = 0;
    for(auto& [t,idx]: q){
        while(!edges.empty() and edges.back()[0]<=t){
            auto [wt,u,v] = edges.back(); edges.pop_back();
            u = dsu.find(u),v=dsu.find(v);
            if(u==v) continue;
            res+=dsu.get(v)*dsu.get(u);
            dsu.merge(u,v);
        }
        ans[idx] = res;
    }
    fr(i,m) cout<<ans[i]<<" \n"[i==m-1];
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}