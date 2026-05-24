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

// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n + 1);
    int init = 0;
    rep(i, 1, n) cin >> a[i], init += a[i];
    vi pref(n + 1, 0), suff(n + 2, 0);
    rep(i, 1, n) pref[i] = pref[i - 1] + abs(a[i]);
    per(i, n, 1) suff[i] = suff[i + 1] + a[i];
    int ans = init;
    int ops = -1;
    rep(i,1,n) if(a[i]>0){
        int curr = pref[i - 1] - a[i] + suff[i + 1];
        if(curr>ans){
            ans = curr;
            ops = i;
        }
    }
    vi arr;
    if(ops!=-1){
        vi tar(n + 2, 1);
        tar[ops] = -1;
        rep(i, 1, ops - 1) tar[i] = (a[i] > 0) ? 1 : -1;
        per(i, n, 1) if (tar[i] != tar[i + 1]) arr.pb(i);
    }
    deque<int> dq;
    for(auto& i: arr){
        if(a[i]>0)
            dq.push_front(i);
        else{
            if(dq.empty())
                dq.push_back(i);
            else
                dq.insert(begin(dq) + 1, i);
        }
    }
    cout << sz(dq) << '\n';
    for(auto& it: dq)
        cout << it << ' ';
    cout << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}