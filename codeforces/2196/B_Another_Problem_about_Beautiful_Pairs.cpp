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
    vi a(n);
    vector<vi> pos(n);
    fr(i, n){
        cin >> a[i];
        if(a[i]<n)
            pos[a[i]].pb(i);
    }
    int ans = 0;
    rep(i,1,n-1){
        for (int j = 1; i * j <n;++j){
            if(pos[i].empty() or pos[j].empty()) continue;
            if(sz(pos[i])<=sz(pos[j])){
                for(auto& idx: pos[i]){
                    int need = idx + i * j;
                    if(need>=n)
                        break;
                    if(a[need]==j)
                        ans++;
                }
            } else{
                for(auto& idx: pos[j]){
                    int need = idx - i * j;
                    if(need>=0 and a[need]==i)
                        ans++;
                }
            }
        }
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}