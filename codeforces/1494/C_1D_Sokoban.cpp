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
int get(vi& a,vi& b){
    int n = sz(a), m = sz(b);
    if(n==0 or m==0)
        return 0;
    vi suff(n + 1, 0);
    int idx = m - 1;
    per(i,n-1,0){
        while(idx>=0 and b[idx]>a[i])
            idx--;
        suff[i] = suff[i + 1] + (idx >= 0 and b[idx] == a[i]);
    }
    int ans = suff[0];
    fr(i,m){
        int cnt = upper_bound(all(a), b[i]) - begin(a);
        if(cnt==0)
            continue;
        int left = b[i] - cnt + 1;
        int add = upper_bound(all(b), b[i]) - lower_bound(all(b), left);
        ans = max(ans, add + suff[cnt]);
    }
    return ans;
}

// Main Function
void solve() {
    int n,m;
    cin >> n >> m;
    vi posa, posb, nega, negb;
    fr(i,n){
        int x;
        cin >> x;
        if(x>0)
            posa.pb(x);
        else
            nega.pb(-x);
    }
    fr(i,m){
        int x;
        cin >> x;
        if(x>0)
            posb.pb(x);
        else
            negb.pb(-x);
    }
    reverse(all(nega));
    reverse(all(negb));
    print(get(posa, posb) + get(nega, negb));
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}