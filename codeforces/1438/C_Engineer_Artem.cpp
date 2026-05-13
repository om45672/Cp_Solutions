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
struct twoSAT{
    int N;
    vector<vi> g, rg;
    vi comp,order,vis,assignment;
    twoSAT(int n){
        N = n;
        g.resize(2 * n);
        rg.resize(2 * n);
    }
    int id(int x,int val){
        return 2 * x + val;
    }
    void addEdge(int u,int v){
        g[u].pb(v);
        rg[v].pb(u);
    }
    void imply(int x,int xv,int y,int yv){
        addEdge(id(x, xv), id(y, yv));
    }
    void addOr(int x,int xv,int y,int yv){
        imply(x, xv ^ 1, y, yv);
        imply(y, yv ^ 1, x, xv);
    }
    void dfs1(int v){
        vis[v] = 1;
        for(auto& it: g[v]) if(!vis[it])
                dfs1(it);
        order.pb(v);
    }
    void dfs2(int v,int c){
        comp[v] = c;
        for(auto& it: rg[v]){
            if(comp[it]==-1)
                dfs2(it, c);
        }
    }
    bool solve(){
        vis.assign(2 * N, 0);
        fr(i, 2 * N) if (!vis[i]) dfs1(i);
        comp.assign(2 * N,-1);
        reverse(all(order));
        int j = 0;
        for (auto &v: order) if(comp[v]==-1)
                dfs2(v, j++);
        assignment.assign(N, 0);
        fr(i,N){
            if(comp[2*i]==comp[2*i+1])
                return false;
            assignment[i] = comp[2 * i] < comp[2 * i + 1];
        }
        return true;
    }
};
// Main Function
void solve() {
    int n,m;
    cin >> n >> m;
    vector<vi> a(n, vi(m));
    for(auto& it: a){
        for(auto& i: it)
            cin >> i;
    }
    auto node = [&](int i,int j){
        return i*m+j;
    };
    twoSAT sat(n * m);
    auto process = [&](int i1, int j1, int i2, int j2)
    {
        int u =node(i1,j1);
        int v = node(i2, j2);
        int d = a[i2][j2] - a[i1][j1];
        if(d==0)
        {
            sat.addOr(u, 1, v, 1);
            sat.addOr(u, 0, v, 0);
        }
        else if (d == 1)
        {
            sat.addOr(u, 0, v, 1);
        }
        else if (d == -1)
        {
            sat.addOr(u, 1, v, 0);
        }
    };
    fr(i,n) fr(j,m){
        if(i+1<n)
            process(i, j, i + 1, j);
        if(j+1<m)
            process(i, j, i, j + 1);
    }
    assert(sat.solve() == true);
    fr(i,n){
        fr(j,m){
            cout << a[i][j] + sat.assignment[node(i, j)] << " ";
        }
        cout << '\n';
    } 
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}