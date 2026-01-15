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
using vll = vector<ll>;
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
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
    int n,maxi;
    vi par,sum;
    DSU(int n){
        this->n = n+1;
        par.resize(n+1);
        sum.resize(n+1,0);
        iota(all(par),0);
        maxi = 0;
    }
    int find(int x){
        return x==par[x]?x:par[x] = find(par[x]);
    }
    void merge(int u,int v){
        u = find(u),v=find(v);
        if(u==v) return ;
        if(sum[u]<sum[v]) swap(u,v);
        par[v] = u;
        sum[u]+=sum[v];
        maxi = max(maxi,sum[u]);
    }
    void change_sum(int node,int val){
        node = find(node);
        sum[node]+=val;
        maxi = max(maxi,sum[node]);
    }
    int get_maxi(){
        return maxi;
    }
};
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    DSU dsu(n);
    vector<bool> alive(n+2,0);
    fr(i,n) cin>>a[i];
    vi q(n);
    fr(i,n) cin>>q[i];
    stack<int> ans;
    while(sz(q)){
        int idx = q.back(); q.pop_back();
        ans.push(dsu.get_maxi());
        alive[idx] = 1;
        dsu.change_sum(idx,a[idx-1]);
        if(idx<n and alive[idx+1]) dsu.merge(idx,idx+1);
        if(idx>1 and alive[idx-1]) dsu.merge(idx,idx-1);
    }
    while(!ans.empty()){
        cout<<ans.top()<<endl;
        ans.pop();
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}