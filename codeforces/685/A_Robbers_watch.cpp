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
string toBase7(long long n) {
    if (n == 0) return "0";
    string res = "";
    while (n > 0) {
        res.push_back(char('0' + (n % 7)));
        n /= 7;
    }
    reverse(res.begin(), res.end());
    return res;
}

int n, m;
string s;
int la, lb;

int dp[28][1<<7][2][2];

int f(int idx = 0, int mask = 0, bool tight = 1, bool phase = 0){
    if(idx == sz(s)) return 1;

    int &ans = dp[idx][mask][tight][phase];
    if(ans != -1) return ans;
    ans = 0;

    int lim = tight ? s[idx] - '0' : 6;

    rep(d, 0, lim){
        if(mask & (1 << d)) continue;

        bool ntight = tight && (d == (s[idx] - '0'));
        bool nphase = phase;
        if(!phase && idx + 1 == la){
            ntight = 1;
            nphase = 1;
        }

        ans += f(idx + 1, mask | (1 << d), ntight, nphase);
    }
    return ans;
}

// Main Function
void solve() {
    cin >> n >> m;

    string a = toBase7(n - 1);
    string b = toBase7(m - 1);

    la = a.size();
    lb = b.size();

    if(la + lb > 7){
        cout << 0 << "\n";
        return;
    }

    s = a + b;
    memset(dp, -1, sizeof dp);
    cout << f() << "\n";
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}
