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
const int N = 1e3 + 5;
int sign[N][N];
vector<pii> adj[N];
int indeg[N], pos[N], val[N];
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    fr(i,m){
        int a, b, c;
        cin >> a >> b >> c;
        sign[b][c] = a;
    }
    rep(i,1,n){
        adj[i].clear();
        indeg[i] = 0;
        if(sign[i][i]==1)
            pos[i] = 1;
        else
            pos[i] = 0;
    }
    bool flag = 1;
    rep(i,1,n){
        rep(j,i+1,n){
            int cur_sign = sign[i][j];
            if(pos[i] and pos[j]){
                if(cur_sign == 2)
                    flag = 0;
            } else if(!pos[i] and !pos[j]){
                if(cur_sign == 1)
                    flag = 0;
            } else if(pos[i] and !pos[j]){
                if(cur_sign == 1){
                    adj[j].pb({i, 0});
                    indeg[i]++;
                } else{
                    adj[i].pb({j, 1});
                    indeg[j]++;
                }
            } else{
                if(cur_sign == 1){
                    adj[i].pb({j, 0});
                    indeg[j]++;
                } else{
                    adj[j].pb({i, 1});
                    indeg[i]++;
                }
            }
        }
    }
    if(!flag)
        print("NO");
    queue<int> q;
    rep(i,1,n){
        if(pos[i])
            val[i] = 0;
        else
            val[i] = 1;
        if(indeg[i]==0)
            q.push(i);
    }
    int vis = 0;
    while(!q.empty()){
        auto node = q.front();
        q.pop();
        vis++;
        for(auto& [nei,wt]: adj[node]){
            if(val[node]+wt>val[nei]){
                val[nei] = val[node] + wt;
            }
            if(!--indeg[nei]){
                q.push(nei);
            }
        }
    }
    if(vis<n)
        print("NO");
    yes;
    rep(i,1,n){
        if(pos[i])
            cout << val[i] << " ";
        else
            cout << -val[i] << " ";
    }
    cout << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}