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
    int n; cin>>n;
    vi a(n);
    fr(i,n) cin>>a[i];
    sort(all(a));
    int maxi = a.back();
    vi phi(maxi+1);
    iota(all(phi),0);
    rep(i,2,maxi){
        if(phi[i]==i){
            for(int j=i;j<=maxi;j+=i) phi[j]-=phi[j]/i;
        }
    }
    vi sum(maxi+1,0);
    int ans = 0;
    per(i,n-1,0){
        for(int j=1;j*j<=a[i];++j){
            if(a[i]%j==0){
                int d1 = j;
                int d2 = a[i]/j;
                ans+=phi[d1]*sum[d1];
                if(d1!=d2) ans+=phi[d2]*sum[d2];
            }
        }
        int t = n-i-1;
        for(int j=1;j*j<=a[i];++j){
            if(a[i]%j==0){
                sum[j]+=t;
                if(j!=a[i]/j) sum[a[i]/j]+=t;
            }
        }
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