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
#define i2 __int128_t 
// Main Function
void solve() {
    int s,m; cin>>s>>m;
    int low =0,high=LINF,ans=-1;
    auto chk = [&](int mid)->bool{
        i2 total = (i2)mid*m;
        if(total<s) return 0;
        i2 diff = total-s;
        for(int i=61;i>=0;--i){
            if(m>>i&1){
                i2 val = ((i2)1)<<i;
                i2 take = diff/val;
                if(take>mid) take = mid;
                diff-=take*val;
            }
        }
        return diff==0;
    };
    while(low<=high){
        int mid = low+(high-low)/2;
        if(chk(mid)) ans = mid,high=mid-1;
        else low = mid+1;
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}