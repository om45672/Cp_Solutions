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
int n,k;
pii get(int num){
    if(num==0) return {0,1};
    auto [x,y] = get(num/2);
    if(x>n) return {INF,INF};
    int c = x*(2*y-x);
    int d = x*x+y*y;
    if(num&1) return {d,c+d};
    return {c,d};
}
int getKth(int b1,int b2){
    auto [x,y] = get(k-2);
    if(x>n) return INF;
    return b1*x+b2*y;
}
// Main Function
void solve() {
    cin>>n>>k;
    int ans = 0;
    rep(a,0,n/2){
        int low=a,high=n;
        int res =-1;
        while(low<=high){
            int mid = (low+high)>>1;
            int x = getKth(a,mid);
            if(x==n){
                res = mid;
                break;
            } else if(x>n) high = mid-1;
            else low = mid+1;
        }
        if(res!=-1) ans++;
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}