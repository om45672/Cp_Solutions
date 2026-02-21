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

// Main Function
void solve() {
    int n,h,k; cin>>n>>h>>k;
    vi a(n);
    int sum = 0;
    fr(i,n) cin>>a[i],sum+=a[i];
    int ans = 0;
    int round = h/sum;
    if(h%sum==0){
        print((round*n)+((round-1)*k));
    }
    ans+=round*(n+k);
    h%=sum;
    multiset<int> forw,back;
    fr(i,n) back.insert(a[i]);
    int curr = 0;
    fr(i,n-1){
        forw.insert(move(back.extract(a[i])));
        curr+=a[i];
        int actual = max(curr-*begin(forw)+*rbegin(back),curr);
        if(actual>=h) print(ans+i+1);
    }
    print(ans+n);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}