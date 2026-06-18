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
string s;
vi can_use;
int dp[12][2];
int pw[12];
int mn_digit;
int f(int idx=0,int tight=1){
    if(idx==sz(s))
        return 0;
    if(!tight){
        return mn_digit * pw[sz(s)-idx-1] + f(idx+1,0);
    }
    int &ans = dp[idx][tight];
    if(ans!=-1)
        return ans;
    ans = LINF;
    int dig = s[idx]-'0';
    for(auto &num: can_use){
        if(num < dig)
            continue;

        int nxt = f(idx+1, num==dig);
        if(nxt==LINF)
            continue;
        ans = min(ans, num * pw[sz(s)-idx-1] + nxt);
    }

    return ans;
}
// Main Function
void solve() {
    int n,k; cin>>n>>k;
    s = to_string(n);
    int ans = LINF;
    for (int mask = 1; mask < (1 << 10);++mask){
        if(__builtin_popcount(mask)!=k)
            continue;
        can_use.clear();
        mn_digit = 12;
        fr(i,10){
            if(mask&(1<<i)){
                can_use.pb(i);
                if(mn_digit==12)
                    mn_digit = i;
            }
        }
        sort(all(can_use));
        fr(i, 12) fr(j, 2) dp[i][j] = -1;
        int res = f();
        if(res!=LINF)
            ans = min(ans, f());
        else{
            if(mn_digit==0){
                if(sz(can_use)==1)
                    continue;
                mn_digit = can_use[1];
            }
            while(mn_digit<n)
                mn_digit *= 10;
            ans = min(ans, mn_digit);
        }
        
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    pw[0] = 1;
    for (int i = 1; i < 12;++i)
        pw[i] = 10 * pw[i - 1];
        cin >> _;
    while (_-- > 0) solve();
    return 0;
}