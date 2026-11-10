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
vi col,depth,in,out,euler;
int T;

uint64_t morton(int x,int y){
    uint64_t ans = 0;
    for(int i=18;i>=0;--i){
        ans = (ans<<2) | 
            (((x>>i)&1)<<1) |
            ((y>>i)&1);
    }
    return ans;
}

void clr(){
    T = 0;
    adj.assign(n+1,{});
    col.assign(n+1,0);
    depth.assign(n+1,0);
    in.assign(n+1,0);
    out.assign(n+1,0);
    euler.assign(n+1,0);
}

void dfs(int node,int d = 1){
    depth[node] = d;
    in[node] = ++T;
    euler[T] = node;
    for(auto& it: adj[node]) dfs(it,1+d);
    out[node] = T;
}

struct Q{
    int l,r,d,id;
    uint64_t ord;
    bool operator<(const Q& o) const {
        return ord<o.ord;
    }
};

// Main Function
void solve() {
    cin>>n;
    clr();
    map<string,int> mpp;
    int cnt = 1;
    vi roots;
    rep(i,1,n){
        string s; cin>>s; 
        if(mpp.find(s)==mpp.end()){
            mpp[s] = cnt;
            ++cnt;
        }
        int r; cin>>r;
        if(r) adj[r].pb(i);
        else roots.pb(i);
        col[i] = mpp[s];
    }
    for(auto it: roots) dfs(it);
    int m; cin>>m;
    vector<Q> queries(m);
    fr(i,m){
        int node, k; cin>>node>>k;
        int d = depth[node]+k;
        queries[i] = {in[node],out[node],d,i,morton(in[node],out[node])};
    }
    map<pii,int> pmm;
    vi arr(n+1);
    int pcnt = 0;
    rep(i,1,n){
        if(pmm.find({depth[i],col[i]}) == pmm.end()){
            pmm[{depth[i],col[i]}] = ++pcnt;
        }
        arr[i] = pmm[{depth[i],col[i]}];
    }
    sort(all(queries));
    vi freq(pcnt+1,0),dist(n+2,0),ans(m);
    
    auto add = [&](int idx){
        int u = euler[idx];
        int d = depth[u];
        int pid = arr[u];
        if(++freq[pid]==1) dist[d]++;
    };

    auto rm = [&](int idx){
        int u = euler[idx];
        int d = depth[u];
        int pid = arr[u];
        if(!--freq[pid]) dist[d]--;
    };

    int L = 1,R=0;
    for(auto& q: queries){
        if(q.d>n){
            ans[q.id] = 0;
            continue;
        }
        while(L>q.l) add(--L);
        while(R<q.r) add(++R);
        while(L<q.l) rm(L++);
        while(R>q.r) rm(R--);
        ans[q.id] = dist[q.d];
    }
    fr(i,m) cout<<ans[i]<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}