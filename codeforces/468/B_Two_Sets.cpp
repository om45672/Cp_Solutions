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
struct TwoSAT{
    int N;
    vector<vi> g, rg;
    vi comp, order, vis, assignment;
    TwoSAT(int n){
        N = n;
        g.resize(2 * n);
        rg.resize(2 * n);
    }
    // 2*x false 2*x+1 true
    int id(int x,int val){
        return 2 * x + val;
    }
    void addImplications(int u,int v){
        g[u].pb(v);
        rg[v].pb(u);
    }
    void addClause(int x,bool xv,int y,bool yv){
        addImplications(id(x, !xv), id(y, yv));
        addImplications(id(y, !yv), id(x, xv));
    }
    void forced(int x,int val){
        addImplications(id(x, !val), id(x, val));
    }
    void addEqual(int x,int y){
        addImplications(id(x, 0), id(y, 0));
        addImplications(id(x, 1), id(y, 1));
        addImplications(id(y, 0), id(x, 0));
        addImplications(id(y, 1), id(x, 1));
    }
    void dfs1(int v){
        vis[v] = 1;
        for(auto& it: g[v]){
            if(!vis[it])
                dfs1(it);
        }
        order.pb(v);
    }
    void dfs2(int v,int c){
        comp[v] = c;
        for(auto& it: rg[v]){
            if(comp[it]==-1)
                dfs2(it, c);
        }
    }
    bool get(){
        vis.assign(2 * N, 0);
        for (int i = 0; i < 2 * N;++i){
            if(!vis[i])
                dfs1(i);
        }
        comp.assign(2 * N, -1);
        reverse(all(order));
        int j = 0;
        for(auto& it: order){
            if(comp[it]==-1)
                dfs2(it, j++);
        }
        assignment.resize(N);
        for (int i = 0; i < N;++i){
            if(comp[id(i,0)]==comp[id(i,1)])
                return false;
            assignment[i] = comp[id(i, 1)] > comp[id(i, 0)];
        }
        return true;
    }
};
// Main Function
void solve() {
    int n, a, b;
    cin >> n >> a >> b;
    vi p(n);
    fr(i, n) cin >> p[i];
    map<int, int> pos;
    fr(i,n)
        pos[p[i]] = i;
    TwoSAT sat(n);
    fr(i,n){
        bool hasA = pos.count(a - p[i]);
        bool hasB = pos.count(b - p[i]);
        if(!hasA and !hasB)
            print("NO");
        if(!hasA){
            sat.forced(i, 1);
        }
        if(!hasB){
            sat.forced(i, 0);
        }
        if(hasA){
            int j = pos[a - p[i]];
            sat.addEqual(i, j);
        }
        if(hasB){
            int j = pos[b - p[i]];
            sat.addEqual(i, j);
        }
    }
    if(!sat.get())
        print("NO");
    yes;
    for(auto& it: sat.assignment){
        cout << it << " ";
    }
    cout << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}