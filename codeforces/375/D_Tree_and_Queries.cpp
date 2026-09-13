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
inline long long hilbertOrder(int x, int y, int pw = 21, int rot = 0) {
    if (pw == 0) return 0;

    int h = 1 << (pw - 1);
    int seg;

    if (x < h) {
        seg = (y < h ? 0 : 3);
    } else {
        seg = (y < h ? 1 : 2);
    }

    seg = (seg + rot) & 3;

    static const int rotateDelta[4] = {3, 0, 0, 1};
    int nrot = (rot + rotateDelta[seg]) & 3;

    int nx = x & (x ^ h);
    int ny = y & (y ^ h);

    long long sub = hilbertOrder(nx, ny, pw - 1, nrot);
    long long add = (long long)seg << (2 * pw - 2);

    if (seg == 1 || seg == 2)
        return add + sub;
    else
        return add + ((1LL << (2 * pw - 2)) - sub - 1);
}
vi in,out,euler,a;
vector<vi> adj;
int timer;
void dfs(int node=0,int par=-1){
    in[node] = timer;
    euler[timer++] = a[node];
    for(auto& it: adj[node]){
        if(it==par) continue;
        dfs(it,node);
    }
    out[node] = timer-1;
}
const int N = 2e5;
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    int maxi = 0;
    euler.assign(n,0);
    a.resize(n);
    fr(i,n) cin>>a[i],maxi = max(maxi,a[i]);
    timer = 0;
    in.assign(n,0);
    out.assign(n,0);
    adj.assign(n,{});
    fr(i,n-1){
        int u,v; cin>>u>>v;
        --u,--v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs();
    struct S{
        int l,r,id,ord,k;
    };
    vector<S> q(m);
    fr(i,m){
        int v,k; cin>>v>>k;
        --v;
        q[i] = {in[v],out[v],i,hilbertOrder(in[v],out[v]),k};  
    }
    sort(all(q),[&](const auto& x,const auto& y){
        return x.ord<y.ord;
    });
    int freq[N],at_least[N];
    auto inc = [&](int x){
        freq[x]++;
        at_least[freq[x]]++;
    };
    auto dec = [&](int x){
        at_least[freq[x]]--;
        freq[x]--;
    };
    vi ans(m,0);
    int L =0,R=-1;
    fr(i,m){
        int l = q[i].l,r=q[i].r;
        while(L>l) inc(euler[--L]);
        while(R<r) inc(euler[++R]);
        while(L<l) dec(euler[L++]);
        while(R>r) dec(euler[R--]);
        if(q[i].k<=n) ans[q[i].id] = at_least[q[i].k];
        else ans[q[i].id] = 0;
    }
    for(auto& it: ans) cout<<it<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}