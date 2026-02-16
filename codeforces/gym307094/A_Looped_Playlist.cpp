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
    int n,p; cin>>n>>p;
    int ans = 0;
    vi a(n);
    int s = 0;
    fr(i,n) cin>>a[i],s+=a[i]; 
    if(p>=s){
        int q = p/s;
        ans = q*n;
        p%=s;
    }
    if(!p){
        cout<<1<<" "<<ans<<endl;
        return ;
    }
    int l=0;
    int curr = 0;
    int mini = LINF;
    auto tmp = a;
    for(auto& it: tmp) a.pb(it);
    n = sz(a);
    int idx = 0;
    for(int r=0;r<n;++r){
        curr+=a[r];
        while(l<=r and curr-a[l]>=p){
            curr-=a[l];
            l++;
        }
        while(r-l+1>sz(tmp)){
            curr-=a[l];
            l++;
        }
        if(curr>=p){
            int len = r-l+1;
            if(len<mini){
                idx = l%sz(tmp);
                mini = min(mini,len);
            }
        }
    }
    cout<<idx+1<<" ";
    print(ans+mini);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}