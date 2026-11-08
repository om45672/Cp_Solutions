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

// Main Function
void solve() {
    int n; cin>>n;
    vi a(n); fr(i,n) cin>>a[i];
    int curr = 0;
    for(int i=1;i<n;++i) curr = max(curr,abs(a[i]-a[i-1]));
    auto chk = [&](int mid){ // TLE ??
        int first = -1,last = -1;
        for(int i=0;i<n-1;++i){
            if(abs(a[i]-a[i+1])>mid){
                if(first == -1) first = i;
                last = i;
            }
        }
        if(first == -1) return true;
        vi maxi(n);
        int cur = n-1;
        for(int i=n-2;i>=0;--i){
            if(2*abs(a[i]-a[i+1])>mid){
                cur = i;
            }
            maxi[i] = cur;
        }
        maxi[n-1] = n-1;
        for(int l=0;l<=first+1;++l){
            int minr = max(l,last);
            int maxr = maxi[l];
            if(minr>maxr) continue;
            for(int r = minr;r<=maxr;++r){
                bool ok = 1;
                if(l and abs(a[l-1]-2*a[r])>mid) ok = false;
                if(r<n-1 and abs(2*a[l]-a[r+1])>mid) ok = false;
                if(ok) return true;
            }
        }
        return false;
    };
    int low = 0,high = curr;
    while(low<=high){
        int mid = (low+high)>>1;
        if(chk(mid)){
            curr = mid;
            high = mid-1;
        } else low = mid+1;
    }
    print(curr);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}