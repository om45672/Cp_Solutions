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
    int n,m; cin>>n>>m;
    vi a(n); fr(i,n) cin>>a[i];
    if(n==1) print(0);
    int ans = 0,curr=0;

    // for m to n-1
    priority_queue<int,vi,greater<>> pq;
    for(int i=m;i<n;++i){
        pq.push(a[i]);
        if(curr+a[i]<0){
            ans++;
            auto rm = pq.top();
            pq.pop();
            curr-=2*rm-a[i];
        } else curr+=a[i];
    }

    // from 0 to m-2
    priority_queue<int> pq1;
    curr = 0;
    for(int i=m-1;i>=1;--i){
        pq1.push(a[i]);
        if(curr+a[i]>0){
            ++ans;
            auto rm = pq1.top();
            pq1.pop();
            curr-=2*rm-a[i];
        } else curr+=a[i];
    }
    if(a[0]<a[0]+curr) ++ans;
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}
