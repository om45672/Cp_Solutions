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
const int N = 1e6 + 5;
int n,m;
vector<vi> a,b;
int dp[N][8];
int in_bin(vi& arr){ // stupid assertion bc
    int ans = 0;
    fr(i,sz(arr)){
        ans += arr[i] * (1 << i);
    }
    return ans;
}
int diff(int x,int y){
    int res = 0;
    fr(i, 3) if( (x & (1 << i)) != (y & (1 << i)) ) res++;
    return res;
}
bool is_valid(int curr,int prev,bool two){
    int s1 = 0, s2 = 0;
    for(auto& num: {curr,prev}){
        if(num&1)
            s1++;
        if(num&2)
            s1++, s2++;
        if(num&4)
            s2++;
    }
    if(two)
        return (s1 & 1);
    return (s1 & 1) and (s2 & 1);
}
int f(int idx,int prev,bool two = false){
    if(idx==n)
        return 0;
    int &ans = dp[idx][prev];
    if(ans!=-1)
        return ans;
    ans = INF;
    for (int mask = 0; mask < 8;++mask){
        if(two and mask==4)
            break;
        if(is_valid(mask,prev,two)){
            ans = min(ans, diff(mask, in_bin(a[idx])) + f(idx + 1, mask,two));
        }
    }
    return ans;
}
// Main Function
void solve() {
    cin >> n >> m;
    a.resize(n, vi(m));
    b.resize(m, vi(n));
    fr(i, n){
        string s;
        cin >> s;
        fr(j, m) a[i][j] = b[j][i] = s[j] - '0';
    }
    int mini = min(n, m);
    if(min(n,m)>3)
        print(-1);
    if(mini==1)
        print(0);
    memset(dp, -1, sizeof dp);
    if(n==mini)
        swap(a, b), swap(n, m);
    int ans = INF;
    for (int mask = 0; mask < 8;++mask){
        if(mini==2){
            if(mask==4)
                break;
        }
        ans = min(ans, diff(mask, in_bin(a[0])) + f(1, mask,mini==2));
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}