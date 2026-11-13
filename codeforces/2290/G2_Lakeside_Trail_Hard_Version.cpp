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
    int n,k; cin>>n>>k;
    vi a(n); fr(i,n) cin>>a[i];
    int low =0,high = 1e15;
    auto chk = [&](int mid){
        auto temp = a;
        fr(i,2*n){
            int curr = i%n;
            int prev = (i-1+n)%n;
            temp[curr] = max(temp[curr],temp[prev]-mid);
        }
        per(i,2*n-1,0){
            int curr = i%n;
            int nxt = (i+1)%n;
            temp[curr] = max(temp[curr],temp[nxt]-mid);
        }
        int req = 0;fr(i,n){
            req+=temp[i]-a[i];
            if(req>k) return false;
        }
        return true;
    };
    while(low<=high){
        int mid = (low+high)>>1;
        if(chk(mid)) high = mid-1;
        else low = mid+1;
    }
    print(low);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}