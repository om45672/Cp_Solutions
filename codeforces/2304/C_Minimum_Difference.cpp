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
    int n,s; cin>>n>>s;
    auto chk =  [&](int mid)->vi{
        int extra = n*mid - n*(n-1)/2 - s;
        if(extra<0) return {};
        int per_head = extra/n;
        int rem = extra%n;
        vi res;
        for(int i=0;i<n;++i){
            res.pb(mid - i - per_head);
        }
        for(int i=n-1;i>=0 and rem;--i){
            res[i]--;
            rem--;
        }
        for(auto& it: res) if(it<=0) return {};
        return res;
    };
    int low = 1,high = INF;
    while(low<=high){
        int mid = (low+high)>>1;
        if(!chk(mid).empty()) high = mid-1;
        else low  = mid+1;
    }
    auto ans = chk(low);
    if(ans.empty()) print(-1);
    for(auto& it: ans) cout<<it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}