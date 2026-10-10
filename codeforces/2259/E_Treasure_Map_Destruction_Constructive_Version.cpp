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
    vector<pii> poss;
    vi diff(n+5,0);
    vi b(n+1);
    rep(i,1,n){
        cin>>b[i];
        if(b[i]==-1) continue;
        int l = max(1LL,i-b[i]+1);
        int r = min(n,i+b[i]-1);
        if(l<=r){
            diff[l]++;
            diff[r+1]--;
        }
        poss.pb({i-b[i],i+b[i]});
    }
    rep(i,1,sz(diff)-1) diff[i]+=diff[i-1];
    bool flag = true;
    for(auto& [l,r]: poss){
        if(l>=1 and l<=n and diff[l]==0) continue;
        if(r>=1 and r<=n and diff[r]==0) continue;
        flag =false;
    }
    if(!flag) print(-1);
    rep(i,1,n) cout<<1-(diff[i]>0); cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}