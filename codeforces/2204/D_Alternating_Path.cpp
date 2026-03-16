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
vector<vi> adj;
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    adj.assign(n + 1, {});
    fr(i,m){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    int ans = 0;
    vi col(n + 1, -1);
    rep(i,1,n){
        if(col[i]!=-1)
            continue;
        queue<int> q;
        q.push(i);
        col[i] = 0;
        int cnt0 = 0, cnt1 = 0;
        cnt0++;
        bool poss = 1;
        while(!q.empty()){
            auto node = q.front();
            q.pop();
            for(auto& it: adj[node]){
                if(col[it]==-1){
                    col[it] = col[node] ^ 1;
                    if(col[it]==0)
                        ++cnt0;
                    else
                        ++cnt1;
                    q.push(it);
                }
                else if(col[it]==col[node]){
                    poss = 0;
                }
            }
        }
        if(poss)
        ans += max(cnt0,cnt1);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}