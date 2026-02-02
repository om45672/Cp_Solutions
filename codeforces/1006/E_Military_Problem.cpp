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
vi order;
vi subtree;
void get_size(int node=0,int par=-1){
    order.pb(node);
    subtree[node] = 1;
    for(auto& it: adj[node]){
        if(it==par) continue;
        get_size(it,node);
        subtree[node]+=subtree[it];
    }
}
// Main Function
void solve() {
    cin>>n;
    order.clear();
    int q; cin>>q;
    subtree.assign(n,0);
    adj.assign(n,{});
    rep(i,1,n-1){
        int p; cin>>p; --p;
        adj[p].pb(i);
    }
    for(auto& it: adj) sort(all(it));
    get_size();
    vector<vi> nxt(n,vi(20,-1));
    for(int i=1;i<n;++i){
        nxt[order[i-1]][0] = order[i];
    }
    for(int i=1;i<20;++i){
        for(int j=0;j<n;++j){
            if(nxt[j][i-1]!=-1)
            nxt[j][i] = nxt[nxt[j][i-1]][i-1];
        }
    }
    while(q--){
        int u,k; cin>>u>>k;
        --u;
        if(subtree[u]<k){
            cout<<-1<<endl;
            continue;
        }
        --k;
        for(int i=0;i<20;++i){
            if(k&(1<<i)) u = nxt[u][i];
        }
        cout<<u+1<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}