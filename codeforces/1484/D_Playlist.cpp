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
    vi s(n), used(n, 0), sp(n);
    fr(i, n) cin >> s[i];
    fr(i, n) sp[i] = (i + 1) % n;
    deque<pii> dq;
    fr(i,n){
        if(gcd(s[i],s[sp[i]])==1)
            dq.pb({i, sp[i]});
    }
    vi ans;
    while(!dq.empty()){
        auto [u, v] = dq.front();
        dq.pop_front();
        if(used[u]==0){
            ans.pb(v + 1);
            sp[u] = sp[v];
            used[v] = 1;
            if(gcd(s[u],s[sp[u]])==1){
                dq.pb({u, sp[u]});
            }
        }
    }
    cout << sz(ans) << " ";
    for(auto& it: ans)
        cout << it << " ";
    cout << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}