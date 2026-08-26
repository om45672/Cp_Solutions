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
const int B = 21;
const int N = 1<<B;
int ff[N],ss[N];
void add(int mask,int idx){
    if(idx>ff[mask]){
        ss[mask] = ff[mask];
        ff[mask] = idx;
    } else if(idx>ss[mask] and idx!=ff[mask]) ss[mask] = idx;
}
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    fill(ff,ff+N,-1);
    fill(ss,ss+N,-1);
    fr(i,n) cin>>a[i],add(a[i],i);
    fr(b,B) fr(mask,N)
    if(!(mask&(1<<b))){
        int sm = mask|(1<<b);
        if(ff[sm]!=-1) add(mask,ff[sm]);
        if(ss[sm]!=-1) add(mask,ss[sm]);
    }
    int maxi = 0;
    fr(i,n-2){
        int best = 0;
        per(b,B-1,0){
            if(!(a[i]&(1<<b))){
                int nm = best|(1<<b);
                if(ss[nm]>i) best = nm;
            }
        }
        maxi = max(maxi,a[i]|best);
    }
    print(maxi);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}