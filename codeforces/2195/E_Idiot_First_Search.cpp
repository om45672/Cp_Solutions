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
vi sz,par;
vector<vi> adj;
void get(int node=0){
    sz[node] = 1;
    for(auto& it: adj[node]){
        get(it);
        sz[node]+=sz[it];
    }
};
// Main Function
void solve() {
    cin>>n;
    adj.assign(n+1,{});
    sz.assign(n+1,0);
    adj[0].pb(1);
    rep(i,1,n){
        int l,r; cin>>l>>r;
        if(l) adj[i].pb(l);
        if(r) adj[i].pb(r);
    }
    get(0);
    queue<int> q;
    q.push(0);
    vi ans(n+1,0);
    ans[0] = 0;
    while(!q.empty()){
        int node = q.front();
        q.pop();
        for(auto& it: adj[node]){
            int add = (2*sz[it]-1)%MOD;
            ans[it] = (ans[node]+add+MOD)%MOD;
            q.push(it);
        }
    }
    rep(i,1,n) cout<<ans[i]<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}