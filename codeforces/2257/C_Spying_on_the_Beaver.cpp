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
int n; 
vector<vi> adj;
vi par,dams,ans;
int dfs(int node=1){
    int curr_dam = dams[node];
    for(auto& nei: adj[node]){
        auto ndam = dfs(nei);
        if(ndam==1){
            if(curr_dam==1){
                ans.pb(nei);
            } else{
                curr_dam = 1;
            }
        }
    }
    return curr_dam;
}
// Main Function
void solve() {
    cin>>n;
    adj.assign(n+1,{});
    par.resize(n+1);
    rep(i,2,n){
        cin>>par[i];
        adj[par[i]].pb(i);
    }
    int m; cin>>m;
    dams.assign(n+1,0);
    rep(i,1,m){
        int a; cin>>a;
        dams[a] = 1;
    }
    ans.clear();
    dfs();
    cout<<sz(ans)<<" ";
    for(auto& it: ans) cout<<it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}