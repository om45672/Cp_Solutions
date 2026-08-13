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
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
const int N = 10005;
// Main Function
void solve() {
    int n,q; cin>>n>>q;
    vector<vi> seg(4*n+5);
    auto add =[&](this auto&& add,int node,int l,int r,int ql,int qr,int val)->void{
        if(l>qr or r<ql) return ;
        if(l>=ql and r<=qr){
            seg[node].pb(val);
            return ;
        }
        int mid = (l+r)>>1;
        add(2*node,l,mid,ql,qr,val);
        add(2*node+1,mid+1,r,ql,qr,val);
    };
    bitset<N> ans;
    fr(i,q){
        int l,r,x; cin>>l>>r>>x;
        --l,--r;
        add(1,0,n-1,l,r,x);
    }
    auto dfs = [&](this auto&& dfs,int node,int l,int r,bitset<N> dp)->void{
        if(l>r) return;
        for(auto& it: seg[node]){
            dp|=(dp<<it);
        }
        if(r==l){
            ans|=dp;
            return ;
        }
        int mid = (l+r)>>1;
        dfs(2*node,l,mid,dp);
        dfs(2*node+1,mid+1,r,dp);
    };
    bitset<N> dp; dp[0] = 1;
    dfs(1,0,n-1,dp);
    vi res;
    rep(i,1,n) if(ans[i]==1) res.pb(i);
    cout<<sz(res)<<endl;
    for(auto& it: res) cout<<it<<" ";
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}