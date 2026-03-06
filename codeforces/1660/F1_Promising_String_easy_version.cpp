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
#define print(x) do{ cout << x << endl; return; } while(0)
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
    string s;
    cin >> s;
    vector<pii> pref(n + 1);
    int plus = 0, minus = 0;
    fr(i,n){
        if(s[i]=='+')
            plus++;
        else
            minus++;
        pref[i] = {plus, minus};
    }
    vector<vi> precomp(n + 1, vi(n + 1, 0));
    fr(i,n){
        int curr = 0,ans=0;
        for (int j = i; j < n;++j){
            if(s[j]=='-')
                curr++;
            else{
                ans += curr / 2;
                curr = 0;
            }
            precomp[i][j] = ans+(curr/2);
        }
    }
    auto isgood = [&](int i, int j)->bool{
        auto[p,m] = pref[j];
        if(i)
            p -= pref[i - 1].ff, m -= pref[i - 1].ss;
        if(p>m)
            return false;
        int diff = m - p;
        if(diff%3!=0)
            return false;
        int need = diff / 3;
        return need <= precomp[i][j];
    };
    int ans = 0;
    fr(i, n) rep(j, i, n - 1) ans += isgood(i, j);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}