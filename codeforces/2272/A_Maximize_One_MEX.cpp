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
int getKth(vi& a,int k){
    int mex = 0;
    set<int> st;
        vi vals;
        for(int x=0;x<sz(a);++x){
            st.insert(a[x]);
            while(st.count(mex))++mex;
            vals.pb(mex);
        }
        sort(rall(vals));
    return vals[k-1];
}
// Main Function
void solve() {
    int n,k; cin>>n>>k;
    vi a(n); fr(i,n) cin>>a[i];
    int max_k = getKth(a,k),px=-1,py=-1;
    fr(i,n) rep(j,i+1,n-1){
        swap(a[i],a[j]);
        int val = getKth(a,k);
        if(val>max_k){
            max_k = val;
            px = i+1,py=j+1;
        }
        swap(a[i],a[j]);
    }
    if(px==-1) print(-1);
    cout<<px<<" "<<py<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}