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
const int N = 2e5 + 5;
int n;
vi a;
int freq[N];
int dp[N][2];
vi arr;
int f(int idx=0,bool started=false){
    if(idx>=n)
        return 0;
    int &ans = dp[idx][started];
    if(ans!=-1)
        return ans;
    if(!started){
        ans = f(idx + 1, false);
        ans = max(ans, f(idx, true)); 
        return ans;
    }
    ans = freq[a[idx]];
    for (int i = 2; i < N;++i){
        int val = a[idx] * i;
        if(val>a.back()) break;
        if(arr[val]==-1)
            continue;
        ans = max(ans,freq[a[idx]]+f(arr[val], 1));
    }
    return ans;
}
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    auto temp = n;
    fr(i, N) freq[i] = 0,dp[i][0]=dp[i][1]=-1;
    fr(i, n) cin >> a[i],freq[a[i]]++;
    sort(all(a));
    a.erase(unique(all(a)), end(a));
    // we can keep atmost 20 unique elements as number will increase very rapidly
    n = a.size();
    arr.assign(a.back() + 1, -1);
    fr(i, n) arr[a[i]] = i;
    print(temp-f());
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}