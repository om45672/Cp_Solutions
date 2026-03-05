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
const int mod = 998244353;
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
const int MAXN = 200'005;
int n, q;
vi g[MAXN];
int tin[MAXN], tout[MAXN], timer;
int euler[MAXN], par[MAXN];

struct SegTre{
    int seg[4 * MAXN];
    bool lazy[4 * MAXN];
    void push(int node){
        if(!lazy[node])
            return;
        seg[2 * node] = seg[2 * node + 1] = 0;
        lazy[2 * node] = lazy[2 * node + 1] = 1;
        lazy[node] = 0;
    }
    void build(int node,int l,int r){
        if(l==r)
            return seg[node] = 0, void();
        int mid = (l + r) >> 1;
        build(2 * node, l, mid);
        build(2 * node + 1, mid + 1, r);
        seg[node] = seg[2 * node] + seg[2 * node + 1];
    }
    void update_white(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql)
            return;
        if(l>=ql and r<=qr){
            seg[node] = 0;
            lazy[node] = 1;
            return;
        }
        push(node);
        int mid = (l + r) >> 1;
        update_white(2 * node, l, mid, ql, qr);
        update_white(2 * node + 1, mid + 1, r, ql, qr);
        seg[node] = seg[2 * node] + seg[2 * node + 1];
    }
    void set_black(int node,int l,int r,int pos){
        if(l==r)
            return seg[node] = 1, void();
        push(node);
        int mid = (l + r) >> 1;
        if(pos<=mid)
            set_black(2 * node, l, mid, pos);
        else
            set_black(2 * node + 1, mid + 1, r, pos);
        seg[node] = seg[2 * node] + seg[2 * node + 1];
    }
    int query(int node,int l,int r,int pos){
        if(l==r)
            return seg[node];
        push(node);
        int mid = (l + r) >> 1;
        if(pos<=mid)
            return query(2 * node, l, mid, pos);
        return query(2 * node + 1, mid + 1, r, pos);
    }
    int find_white(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql)
            return -1;
        if(seg[node]==r-l+1)
            return -1;
        if(l==r)
            return l;
        push(node);
        int mid = (l + r) >> 1;
        int res = find_white(2 * node, l, mid, ql, qr);
        if(res!=-1)
            return res;
        return find_white(2 * node + 1, mid + 1, r, ql, qr);
    }
} seg;

void dfs(int node=1){
    tin[node] = ++timer;
    euler[timer] = node;
    for(auto& it: g[node]){
        par[it] = node;
        dfs(it);
    }
    tout[node] = timer;
}

// Main Function
void solve() {
    cin >> n >> q;
    for (int i = 2; i <= n;++i){
        int p;
        cin >> p;
        g[p].push_back(i);
    }
    dfs();
    seg.build(1, 1, n);
    while(q--){
        int t, v;
        cin >> t >> v;
        if(t==1){
            int curr = tin[v];
            while(curr<=tout[v]){
                int w_tin = seg.find_white(1, 1, n, curr, tout[v]);
                if(w_tin==-1)
                    break;
                seg.set_black(1, 1, n, w_tin);
                curr = tout[euler[w_tin]] + 1;
            }
        }
        else if(t==2)
            seg.update_white(1, 1, n, tin[v], tout[v]);
        else{
            if(seg.query(1,1,n,tin[v]))
                cout << "black\n";
            else
                cout << "white\n";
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