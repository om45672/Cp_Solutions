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
    vi cnt(m+5,0),suff(m+5,0);
    int sum =0,mx=0;
    fr(i,n){
        int x; cin>>x;
        cnt[x]++;
        sum+=x;
        mx = max(mx,x);
    }
    per(i,m,0) suff[i] = suff[i+1]+cnt[i];
    int pwr = 1;
    vi ans;
    rep(k,1,m){
        pwr*=2;
        if(pwr>mx) break;
        int res = 0;
        rep(j,1,mx){
            int curr = 0;
            int num = j;
            rep(_,1,pwr-1){
                if(num>mx) break;
                curr+=suff[num];
                num+=j;
            }
            if(pwr*j<=mx) curr+=cnt[pwr*j];
            res = max(res,curr);
        }
        ans.pb(res);
    }
    while(sz(ans)<m) ans.pb(sum);
    for(auto& it: ans) cout<<it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}