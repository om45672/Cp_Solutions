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
    vi par,add,delta;
    DSU(int n){
        par.resize(n);
        iota(all(par),0);
        add.assign(n,0);
        delta.assign(n,0);
    }
    int find(int x){
        if(par[x]==x) return x;
        int p = par[x];
        par[x] = find(par[x]);
        delta[x]+=delta[p];
        return par[x];
    }
    void sum(int x,int v){
        add[find(x)]+=v;
    }
    void merge(int x,int y){
        x = find(x),y=find(y);
        if(x==y) return ;
        par[y] = x;
        delta[y] = add[y]-add[x];
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    DSU dsu(n+1);
    while(m--){
        string s; cin>>s;
        if(s[0]=='j'){
            int x,y; cin>>x>>y;
            dsu.merge(x,y);
        }
        else if(s[0]=='a'){
            int x,v; cin>>x>>v;
            dsu.sum(x,v);
        }
        else{
            int x; cin>>x;
            int px = dsu.find(x);
            cout<<dsu.add[px]+dsu.delta[x]<<endl;
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}