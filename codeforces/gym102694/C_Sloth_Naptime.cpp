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
const int MAXN = (1<<19);
int n;
vector<vi> adj;
int nxt[20][MAXN];
vi depth;
void get_par(int node = 0,int par = -1,int d = 1){
    depth[node] = d;
    nxt[0][node] = par;
    for(auto& it: adj[node]){
        if(it==par) continue;
        get_par(it,node,1+d);
    }
}
int Lca(int a,int b){
    if(depth[a]<depth[b]) swap(a,b);
    int diff = depth[a]-depth[b];
    for(int i=0;i<20;++i){
        if(diff&(1<<i)){
            a = nxt[i][a];
        }
    }
    if(a==b) return a;
    for(int i=19;i>=0;--i){
        if(nxt[i][a]!=nxt[i][b]){
            a = nxt[i][a];
            b = nxt[i][b];
        }
    }
    return nxt[0][a];
}
inline int get_dist(int a,int b){
    return depth[a]+depth[b]-2*depth[Lca(a,b)];
}
// Main Function
void solve() {
    memset(nxt,-1,sizeof nxt);
    cin>>n;
    adj.assign(n,{});
    depth.assign(n,0);
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    int q; cin>>q;
    get_par();
    for(int i=1;i<20;++i){
        fr(j,n){
            if(nxt[i-1][j]!=-1)
            nxt[i][j] = nxt[i-1][nxt[i-1][j]];
        }
    }
    while(q--){
        int a,b,c; cin>>a>>b>>c;
        --a,--b;
        int lca = Lca(a,b);
        int la = get_dist(a,lca);
        int lb = get_dist(b,lca);
        if(get_dist(a,b)<=c){
            cout<<b+1<<endl;
            continue;
        }
        if(c==la){
            cout<<lca+1<<endl;
            continue;
        }
        else if(c<la){
            for(int i=0;i<20;++i){
                if(c&(1<<i)) a = nxt[i][a];
            }
            cout<<a+1<<endl;
        }
        else{
            c-=la;
            c = (lb-c);
            for(int i=0;i<20;++i){
                if(c&(1<<i)) b = nxt[i][b];
            }
            cout<<b+1<<endl;
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}