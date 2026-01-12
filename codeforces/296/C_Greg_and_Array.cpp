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
using T = tuple<int,int,int>;
const int N = 1e5;
// Main Function
void solve() {
    int n,m,k; cin>>n>>m>>k;
    vi a(n);
    fr(i,n) cin>>a[i];
    vector<T> ops(m);
    for(auto& [l,r,d]: ops){
        cin>>l>>r>>d;
        --l,--r;
    }
    vector<int> sweep(m+1);
    fr(i,k){
        int x,y; cin>>x>>y;
        --x,--y;
        sweep[x]++; sweep[y+1]--;
    }
    for(int i=1;i<sz(sweep);++i) sweep[i]+=sweep[i-1];
    fr(i,m){
        auto& [l,r,d] = ops[i];
        d*=sweep[i];
    }
    sweep.assign(N+1,0);
    for(auto& [l,r,d]: ops){
        sweep[l]+=d;
        sweep[r+1]-=d;
    }
    for(int i=1;i<sz(sweep);++i) sweep[i]+=sweep[i-1];
    fr(i,n){
        cout<<a[i]+sweep[i]<<" \n"[i==n-1];
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}