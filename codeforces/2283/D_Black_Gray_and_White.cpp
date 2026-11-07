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
vector<vi> adj,up;
const int LOG = 20;
vi depth;

void dfs(int node=1,int par=0,int d=0){
    depth[node] = d;
    up[node][0] = par;
    for(int i=1;i<LOG;++i) up[node][i] = up[up[node][i-1]][i-1];
    for(auto& nei: adj[node]){
        if(nei==par) continue;
        dfs(nei,node,1+d);
    }
}

int getLCA(int u,int v){
    if(depth[u]<depth[v]) swap(u,v);
    int diff = depth[u]-depth[v];
    for(int i=0;i<LOG;++i) if((diff>>i)&1) u = up[u][i];
    if(u==v) return u;
    for(int i=LOG-1;i>=0;--i){
        if(up[u][i]!=up[v][i]){
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}

pii chk(int k){
    vi black(n+1,0);
    vi val(n+1,0);
    int b = 0;
    rep(i,1,n){
        int v = k-i;
        if(v>i and v<=n){
            black[i] = black[v] = 1;
            val[i]++,val[v]++;
            val[getLCA(i,v)]-=2;
            b+=2;
        }
    }
    if(b==0) return {0,0};
    vi cov(n+1,0);
    auto f = [&](this auto&& f,int node=1,int par=1)->void{
        cov[node] = val[node];
        for(auto& nei: adj[node]){
            if(nei!=par){
                f(nei,node);
                cov[node]+=cov[nei];
            }
        }
    };
    f();
    int g = 0;
    rep(i,1,n){
        if(!black[i]){
            bool covered = cov[i]>0;
            for(auto& nei: adj[i]){
                if(nei!=up[i][0] and cov[nei]>0){
                    covered = 1;
                    break;
                }
            }
            if(covered) g++;
        }
    }
    return {b,g};
}
// Main Function
void solve() {
    cin>>n;
    adj.assign(n+1,{});
    fr(i,n-1){
        int u,v; cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    depth.resize(n+1,0);
    up.assign(n+1,vi(LOG,0));
    dfs();
    pii best = {-1,-1};
    int bestK = -1;
    for(int k: {n,n+1,n+2}){
        if(k<1 or k>2*n) continue;
        pii res =chk(k);
       if(res>best){
        best = res;
        bestK = k;
       }
    }
    print(bestK);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}