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
vector<vi> adj;
vi sub,col,ans,mx,sumCol;
vector<unordered_map<int,int>> cnt;
void dfs(int node=0,int par=-1){
   int bigChild = -1;
   int bigSize = 0;
   for(auto& it: adj[node]){
    if(it==par) continue;
        dfs(it,node);
        if(sz(cnt[it])>bigSize){
            bigSize = sz(cnt[it]);
            bigChild = it;
        }
    }
    if(bigChild!=-1){
        cnt[node].swap(cnt[bigChild]);
        swap(mx[node],mx[bigChild]);
        swap(sumCol[node],sumCol[bigChild]);
    }
    for(auto& it: adj[node]){
        if(it==par or it==bigChild) continue;
        for(auto& [x,y]: cnt[it]){
            cnt[node][x]+=y;
            int curr = cnt[node][x];
            if(curr>mx[node]){
                mx[node] = curr;
                sumCol[node] = x;
            }
            else if(curr==mx[node]){
                sumCol[node]+=x;
            }
        }
    }
    {
        int c = col[node];
        cnt[node][c]++;
        int curr = cnt[node][c];
        if(curr>mx[node]){
            mx[node]=curr;
            sumCol[node] = c;
        }
        else if(curr==mx[node]){
            sumCol[node]+=c;
        }
    }
    ans[node] = sumCol[node];
}
// Main Function
void solve() {
    cin>>n;
    adj.assign(n,{});
    sub.assign(n,0);
    col.assign(n,0);
    ans.assign(n,0);
    cnt.assign(n,{});
    mx.assign(n,0);
    sumCol.assign(n,0);
    fr(i,n) cin>>col[i];
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs();
    fr(i,n) cout<<ans[i]<<" \n"[i==n-1];
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}