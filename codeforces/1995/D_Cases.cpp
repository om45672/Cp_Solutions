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
    int n,c,k; cin>>n>>c>>k;
    string s; cin>>s;
    vi bad(1<<c,0);
    vi cnt(c,0); 
    const int FULL = (1<<c)-1;
    int mask =0;
    fr(i,k){
        if(cnt[s[i]-'A']==0){
            mask|=(1<<(s[i]-'A'));
        }
        cnt[s[i]-'A']++;
    }
    if(k<n){
        bad[FULL^mask] = 1;
    }
    for(int i=1;i<=n-k;++i){
        cnt[s[i-1]-'A']--;
        if(cnt[s[i-1]-'A']==0) mask&=~(1<<(s[i-1]-'A'));
        if(cnt[s[i+k-1]-'A']==0) mask|=(1<<(s[i+k-1]-'A'));
        cnt[s[i+k-1]-'A']++;
        bad[FULL^mask] = 1;
    }
    bad[FULL^(1<<(s.back()-'A'))] = 1;
    fr(b,c) fr(mask,FULL+1)
    if((mask>>b)&1) if(bad[mask]) bad[mask^(1<<b)] = bad[mask];
    int32_t ans = c;
    fr(i,FULL+1) if(!bad[i]) ans = min(ans,__builtin_popcount(i));
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}