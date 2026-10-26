#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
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
const int MAXN = 200'005;
int val[MAXN];
vi adj[MAXN];

int timer = 0;
int in[MAXN], out[MAXN];
int euler[MAXN];

inline unsigned __int128 morton4D(int x, int y, int z, int w) {
    unsigned __int128 ans = 0;
    for (int i = 18; i >= 0; --i) {
        ans = (ans << 4) | 
              (((x >> i) & 1) << 3) | 
              (((y >> i) & 1) << 2) | 
              (((z >> i) & 1) << 1) | 
               ((w >> i) & 1);
    }
    return ans;
}

struct Query {
    int l1, r1, l2, r2, id;
    unsigned __int128 ord;
    
    void calc_ord() {
        ord = morton4D(l1, r1, l2, r2);
    }
    
    bool operator<(const Query& other) const {
        return ord < other.ord;
    }
};

const int B = 700;
const int MAXB = (MAXN/B)+2;

int freq[MAXN],freq_cnt[MAXN];
short block_cnt[MAXN][MAXB];
int max_freq = 0;

void dfs(int node=1,int par=0){
    in[node] = ++timer;
    euler[timer] = node;
    for(auto& it: adj[node]) if(it!=par) dfs(it,node);
    out[node] = timer;
}

void add(int idx){
    int v = val[euler[idx]],f=freq[v];
    if(f){
        block_cnt[f][v/B]--;
        freq_cnt[f]--;
    }
    freq[v] = ++f;
    block_cnt[f][v/B]++;
    freq_cnt[f]++;
    if(f>max_freq) max_freq = f;
}

void remove(int idx){
    int v = val[euler[idx]],f=freq[v];
    block_cnt[f][v/B]--;
    freq_cnt[f]--;
    freq[v] = --f;
    if(f){
        block_cnt[f][v/B]++;
        freq_cnt[f]++;
    }
    if(max_freq>0 and freq_cnt[max_freq]==0) --max_freq;
}
int get_best(){
    for(int b=0;b<MAXB;++b){
        if(block_cnt[max_freq][b]){
            int l = b*B,r=min(MAXN-1,l+B-1);
            rep(v,l,r) if(freq[v]==max_freq) return v;
        }
    }
    return 0;
}

// Main Function
void solve() {
    int n; cin>>n;
    rep(i,1,n) cin>>val[i];
    rep(i,1,n-1){
        int u,v; cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    dfs(1);
    int q; cin>>q;

    vector<Query> queries(q);
    fr(i,q){
        int u,v; cin>>u>>v;
        queries[i].l1 = in[u],queries[i].r1 = out[u];
        queries[i].l2 = in[v],queries[i].r2 = out[v];
        queries[i].id = i, queries[i].calc_ord();
    }
    sort(all(queries));
    vi ans(q);
    int L1=1,R1=0,L2=1,R2=0;
    for(const auto& Q: queries){
        while(L1>Q.l1) add(--L1);
        while(R1<Q.r1) add(++R1);
        while(L1<Q.l1) remove(L1++);
        while(R1>Q.r1) remove(R1--);

        while(L2>Q.l2) add(--L2);
        while(R2<Q.r2) add(++R2);
        while(L2<Q.l2) remove(L2++);
        while(R2>Q.r2) remove(R2--);

        ans[Q.id] = get_best();
    }
    fr(i,q) cout<<ans[i]<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}