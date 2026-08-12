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
    vector<int> par,cx,cy;
    int ans;
    stack<pair<int&,int>> st;
    Rollback(int n): par(n),ans(0),cx(n,0),cy(n,0){
        iota(all(par),0);
        fr(i,n){
            if(i<=300000) cx[i] = 1;
            else cy[i] = 1;
        }
    }
    int find(int x){
        while(x!=par[x]) x = par[x];
        return x;
    }
    void unite(int a,int b){
        a = find(a),b=find(b);
        if(a==b) return ;
        if(cx[a]+cy[a]<cx[b]+cy[b]) swap(a,b);
        st.emplace(par[b],par[b]);
        st.emplace(cx[a],cx[a]);
        st.emplace(cy[a],cy[a]);
        st.emplace(ans,ans);
        ans-=cx[a]*cy[a]+cx[b]*cy[b];
        par[b] = a;
        cx[a]+=cx[b];
        cy[a]+=cy[b];
        ans+=cx[a]*cy[a];
    }
    int snap(){
        return st.size();
    }
    void rollback(int snap){
        while(st.size()>snap){
            st.top().ff = st.top().ss;
            st.pop();
        }
    }
};
vector<vector<pii>> seg;
void add(int node,int l,int r,int ql,int qr,pii e){
    if(l>=qr or r<=ql) return ;
    if(l>=ql and r<=qr){
        seg[node].pb(e);
        return ;
    }
    int mid = (l+r)>>1;
    add(2*node,l,mid,ql,qr,e);
    add(2*node+1,mid,r,ql,qr,e);
}
Rollback* dsu;
void dfs(int node,int l,int r){
    if(l>=r) return ;
    int snap = dsu->snap();
    for(auto& [u,v]: seg[node]){
        dsu->unite(u,v);
    }
    if(r-l==1){
        cout<<dsu->ans<<" ";
    } else{
        int mid = (l+r)>>1;
        dfs(2*node,l,mid);
        dfs(2*node+1,mid,r);
    }
    dsu->rollback(snap);
}
// Main Function
void solve() {
    int q; cin>>q;
    if(q==0) return;
    seg.assign(4*q+5,{});
    Rollback obj(600005);
    dsu = &obj;
    map<pii,int> start;
    fr(i,q){
        int x,y; cin>>x>>y;
        y+=300000;
        if(start.count({x,y})){
            add(1,0,q,start[{x,y}],i,{x,y});
            start.erase({x,y});
        }else{
            start[{x,y}] = i;
        }
    }
    for(auto& [e,l]: start) add(1,0,q,l,q,e);
    dfs(1,0,q);
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}