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
#define yes cout << "Yes\n"
#define no cout << "No\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
int n,m;
vector<vi> adj;
vi ans; 
vector<map<int,int>> cnt;
vector<vector<pii>> query;
string s; 
void dfs(int node=0,int d=1){
    cnt[node][d] = (1LL<<(s[node]-'a'));
    for(auto& it: adj[node]){
        dfs(it,1+d);
        if(sz(cnt[it])>sz(cnt[node])){
            swap(cnt[it],cnt[node]);
        }
        for(auto& [x,y]: cnt[it]){
            cnt[node][x]^=y;
        }
        cnt[it].clear();
    }
    for(auto [h,idx]: query[node]){
        if(cnt[node].count(h)){
            int mask = cnt[node][h];
            if((mask&(mask-1))==0) ans[idx]=1;
            else ans[idx]=0;
        }
        else ans[idx] = 1;
    }
}
// Main Function
void solve() {
    cin>>n>>m;
    adj.assign(n,{});
    query.assign(n,{});
    cnt.assign(n,{});
    rep(i,1,n-1){
        int p; cin>>p; --p;
        adj[p].pb(i);
    }
    cin>>s;
    ans.assign(m,0);
    fr(i,m){
        int v,h; cin>>v>>h;
        --v;
        query[v].pb({h,i});
    }
    dfs();
    fr(i,m) ans[i]?yes:no; 
}
signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}