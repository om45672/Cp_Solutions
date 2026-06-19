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
int n;
vi a;
int normalize(int num,int k){
    num %= k;
    if(num<0)
        num += k;
    return num;
}
unordered_map<int, int> mpp;
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    fr(i, n) cin >> a[i];
    int lim = (n + 1) / 2;
    unordered_map<int, int> mpp;
    int cnt = 0;
    for (auto& it : a) {
        cnt = max(cnt, ++mpp[it]);
        if (cnt >= lim)
            print(-1);
    }
    vi poss;
    fr(i, n) {
        rep(j, i + 1, n - 1) {
            int diff = abs(a[i] - a[j]);
            if (diff == 0) continue;
            
            for (int d = 1; d * d <= diff; ++d) {
                if (diff % d == 0) {
                    poss.pb(d);
                    if (d * d != diff) {
                        poss.pb(diff / d);
                    }
                }
            }
        }
    }
    sort(all(poss));
    poss.erase(unique(all(poss)), poss.end());
    reverse(all(poss));
    vi rems(n);
    for (int k : poss) {
        fr(i, n) {
            rems[i] = normalize(a[i], k);
        }
        sort(all(rems));
        int maxi = 0;
        int cnt = 0;
        fr(i, n) {
            if (i == 0 || rems[i] == rems[i - 1]) {
                cnt++;
            } else {
                maxi = max(maxi, cnt);
                cnt = 1;
            }
        }
        maxi = max(maxi, cnt);

        if (maxi >= lim) {
            print(k);
        }
    }

    print(-1);
}
signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}