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
    int n;
    vi par;
    DSU(int n){
        this->n = n+1;
        par.resize(n+1);
        iota(all(par),0);
    }
    int find(int x){
        return x==par[x]?x:par[x]=find(par[x]);
    }
    void merge(int u,int v){
        u = find(u),v=find(v);
        if(u==v) return ;
        par[v] = u;
    }
};
// Main Function
void solve() {
    int n,q; cin>>n>>q;
    DSU dsu(n),ranges(n);
    while(q--){
        int type; cin>>type;
        int x,y; cin>>x>>y;
        if(type==1) dsu.merge(x,y);
        else if(type==2){
           int curr = ranges.find(x);
           while(curr<y){
            dsu.merge(curr,curr+1);
            ranges.par[curr] = ranges.find(curr+1);
            curr = ranges.find(curr);
           }
        }
        else{
            x = dsu.find(x),y=dsu.find(y);
            if(x==y) yes;
            else no;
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