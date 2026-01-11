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
int n;
vector<char> a;
vector<vi> adj;
using T = tuple<int,int,int>;
vector<T> cnt;
void dfs(int node=0,int par = -1){
    int one =0,zero=0,q=0;
    for(auto& it: adj[node]){
        if(it==par) continue;
        dfs(it,node);
        auto [o,z,qq] = cnt[it];
        one+=o,zero+=z,q+=qq;
    }
    if(a[node]=='1') one++;
    else if(a[node]=='0') zero++;
    else q++;
    cnt[node] = {one,zero,q};
}
// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    cnt.resize(n,{0,0,0});
    fr(i,n){
        cin>>a[i];
    }
    adj.assign(n,{});
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs();
    map<int,int> freq;
    for(int i=1;i<n;++i){
        auto [o,z,q] = cnt[i];
        freq[o+z+q]++;
    }
    int one = get<0>(cnt[0]);
    int total = get<2>(cnt[0]);
    int low = one,high=one+total;
    int ans =0;
    for(auto& [val,f]: freq){
        if(val>=low and val<=high) ans =max(ans,f);
    }
    cout<<ans<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}