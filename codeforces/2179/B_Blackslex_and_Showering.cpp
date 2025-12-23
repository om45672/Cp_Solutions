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
#define mp make_pair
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
    vi a(n);
    int sum = 0;
    fr(i,n){
        cin>>a[i];
    }
    for(int i=1;i<n;++i){
        sum+=abs(a[i]-a[i-1]);
    }

    int min_delta = 0; 
    
    for(int i=0;i<n;++i){
        int delta = 0;
        if(i==0){
            delta = -abs(a[1]-a[0]);
        }
        else if(i==n-1){
            delta = -abs(a.back()-a[n-2]);
        }
        else{
            int x = abs(a[i]-a[i-1]);
            int y = abs(a[i+1]-a[i]);
            int z = abs(a[i+1]-a[i-1]);
            delta = z-x-y;
        }
        min_delta = min(min_delta, delta); 
    }
    cout<<sum+min_delta<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}