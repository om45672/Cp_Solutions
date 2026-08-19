#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = uint64_t;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
#define vf views::filter
const int MOD = 1e9 + 7;
const int mod = 998244353;
const int INF = 1e9;
const int LINF = 1e18;
#define print(x) do{ cout << x << '\n'; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "Yes\n"
#define no cout << "No\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
struct Fenwick2D{
    int n,m; 
    vector<vector<ll>> bit;
    Fenwick2D(int n,int m): n(n),m(m){
        bit.assign(n+2,vector<ll>(m+2,0));
    }
    void add(int x,int y,ll val){
        for(int i=x;i<=n;i+=i&-i)
            for(int j=y;j<=m;j+=j&-j)
                bit[i][j]+=val;
    }
    ll sum(int x,int y){
        ll s =0;
        for(int i=x;i>0;i-=i&-i)
            for(int j=y;j>0;j-=j&-j)
                s+=bit[i][j];
        return s;
    }
    void update(int r1,int c1,int r2,int c2,ll val){
        add(r1,c1,val);
        add(r1,c2+1,-val);
        add(r2+1,c1,-val);
        add(r2+1,c2+1,val);
    }
};
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
// Main Function
void solve() {
    int n,m,q; cin>>n>>m>>q;
    map<array<int,4>,ll> mpp;
    Fenwick2D ft(n,m);
    fr(i,q){
        int t; cin>>t;
        int r1,c1,r2,c2;
        cin>>r1>>c1>>r2>>c2;
        array<int,4> rect = {r1,c1,r2,c2};
        if(t==1){
           ll h = rng();
           mpp[rect] = h;
           ft.update(r1,c1,r2,c2,h);
        } else if(t==2){
            ll h = mpp[rect];
            ft.update(r1,c1,r2,c2,-h);
            mpp.erase(rect);
        } else{
            (ft.sum(r1,c1)==ft.sum(r2,c2))?yes:no;
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}