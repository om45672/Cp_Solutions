#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif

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
struct TwoSAT {
    int N;
    vector<vector<int>> g, rg;
    vector<int> comp, order, vis,ans;

    TwoSAT(int n) {
        N = n;
        g.resize(2 * n);
        rg.resize(2 * n);
    }

    int id(int x, int val) {
        return 2 * x + val;
    }

    void addEdge(int u, int v) {
        g[u].push_back(v);
        rg[v].push_back(u);
    }

    void imply(int x, int xv, int y, int yv) {
        addEdge(id(x, xv), id(y, yv));
    }

    void addOr(int x, int xv, int y, int yv) {
        imply(x, xv ^ 1, y, yv);
        imply(y, yv ^ 1, x, xv);
    }

    void dfs1(int node) {
        vis[node] = 1;

        for (auto &it : g[node]) {
            if (!vis[it]) {
                dfs1(it);
            }
        }

        order.push_back(node);
    }

    void dfs2(int node, int c) {
        comp[node] = c;

        for (auto &it : rg[node]) {
            if (comp[it] == -1) {
                dfs2(it, c);
            }
        }
    }

    bool solve() {
        vis.assign(2 * N, 0);
        comp.assign(2 * N, -1);
        order.clear();

        for (int i = 0; i < 2 * N; i++) {
            if (!vis[i]) {
                dfs1(i);
            }
        }

        reverse(order.begin(), order.end());

        int j = 0;

        for (int i = 0; i < 2 * N; i++) {
            if (comp[order[i]] == -1) {
                dfs2(order[i], j++);
            }
        }
        ans.assign(N, 0);
        for (int i = 0; i < N; i++) {
            if (comp[2 * i] == comp[2 * i + 1]) {
                return false;
            }
            ans[i] = comp[2 * i] < comp[2 * i + 1];
        }

        return true;
    }
};
// Main Function
void solve() {
    int n;
    cin >> n;
    vector<string> a(n), b(n);
    fr(i, n) cin >> a[i];
    fr(i, n) cin >> b[i];
    TwoSAT sat(2 * n);
    string s;
    cin >> s;
    fr(i,n){
        fr(j,n){
            int diff = (a[i][j] != b[i][j]);
            if(s[i]=='0' and s[j]=='0'){
                if(diff==1)
                    print(-1);
            } else if(s[i]=='0' and s[j]=='1'){
                sat.addOr(i, diff, i, diff);
            } else if(s[i]=='1' and s[j]=='0'){
                sat.addOr(j + n, diff, j + n, diff);
            } else{
                if(diff==0){
                    sat.addOr(i, 1, j + n, 0);
                    sat.addOr(i, 0, j + n, 1);
                } else{
                    sat.addOr(i, 1, j + n, 1);
                    sat.addOr(i, 0, j + n, 0);
                }
            }
        }
    }
    if(!sat.solve())
        print(-1);
    cout << count(all(sat.ans), 1) << '\n';
    fr(i, n){
        if(sat.ans[i])
        cout << "row " << i << '\n';
    }
    fr(j,n){
        if(sat.ans[j+n])
            cout << "col " << j << '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}