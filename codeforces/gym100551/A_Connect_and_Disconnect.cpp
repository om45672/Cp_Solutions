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
#define print(x) do{ cout << x << '\n'; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
struct Rollback{
    vi par,sz;
    vector<pair<int&,int>> st;
    int comp_cnt;
    Rollback(int n): par(n),sz(n,1),comp_cnt(n){
        iota(all(par),0);
    }
    int find(int x){
        return x==par[x]?x:find(par[x]);
    }
    void unite(int a,int b){
        a = find(a),b=find(b);
        if(a==b) return ;
        if(sz[a]<sz[b]) swap(a,b);
        st.eb(par[b],par[b]);
        st.eb(sz[a],sz[a]);
        st.eb(comp_cnt,comp_cnt);
        par[b] = a;
        sz[a]+=sz[b];
        comp_cnt--;
    }
    int snap(){
        return st.size();
    }
    void rollback(int snap){
        while(st.size()>snap){
            st.back().ff = st.back().ss;
            st.pop_back();
        }
    }
};
vector<vector<pii>> seg;
void add(int node,int l,int r,int ql,int qr,pii e){
    if(qr<=l or r<=ql) return ;
    if(ql<=l and r<=qr){
        seg[node].pb(e);
        return ;
    }
    int mid = (l+r)/2;
    add(2*node,l,mid,ql,qr,e);
    add(2*node+1,mid,r,ql,qr,e);
}
Rollback *dsu;
vector<char> type;
void dfs(int node,int l,int r){
    int snap = dsu->snap();
    for(auto& [u,v]: seg[node]){
        dsu->unite(u,v);
    }
    if(r-l==1){
        if(type[l]=='?'){
            cout<<dsu->comp_cnt<<endl;
        }
    } else{
        int mid = (l+r)>>1;
        dfs(2*node,l,mid);
        dfs(2*node+1,mid,r);
    }
    dsu->rollback(snap);
}
// Main Function
void solve() {
    int n,k; cin>>n>>k;
    if(k==0) return ;
    seg.assign(4*k+5,{});
    Rollback obj(n);
    dsu = &obj;
    map<pii,int> start;
    type.resize(k);
    vector<pii> edge(k);
    fr(i,k){
        char c; cin>>c;
        if(c=='?'){
            type[i] = c;
            continue;
        }
        int u,v; cin>>u>>v;
        --u,--v;
        if(u>v) swap(u,v);
        type[i] = c;
        edge[i] = {u,v};
        if(c=='+'){
            start[{u,v}] = i;
        } else {
            int l = start[{u,v}];
            add(1,0,k,l,i,{u,v});
            start.erase({u,v});
        }
    }
    for(auto& [e,l]: start) add(1,0,k,l,k,e);
    dfs(1,0,k);
}

signed main() {
    OmPatel();
    int _ = 1;
    freopen("connect.in","r",stdin);
    freopen("connect.out","w",stdout);
    while (_ --> 0x0) solve();
    return 0;
}