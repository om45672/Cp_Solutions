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
/*
    ai - ai-1 <=k
    ai-i*k <= ai-1-(i-1)*k

    di = ai-i*k
    di<=di-1. // d should be in  non-increasing
    
*/
// Main Function
void solve() {
    int n,k; cin>>n>>k;
    vi a(n); fr(i,n) cin>>a[i];
    vi d(n),pref(n+1,0);
    fr(i,n){
        d[i] = a[i]-i*k;
        pref[i+1] = pref[i]+d[i];
    }
    cout<<0<<" ";
    rep(i,1,n-2){
        int base = 0;
        if(a[i-1]+k<a[i+1]){
            int tar = d[i-1]-k;
            int l = i+1,r=n-1,idx=i;
            while(l<=r){
                int mid = (l+r)>>1;
                if(d[mid]>tar){
                    idx = mid;
                    l = mid+1;
                } else r = mid-1;
            }
            int cnt = idx-i;
            int sum = pref[idx+1]-pref[i+1];
            base+=sum-cnt*tar;
        }
        cout<<base<<" ";
    }
    if(n>1) cout<<0;
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}