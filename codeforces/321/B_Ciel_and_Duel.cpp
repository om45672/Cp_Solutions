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
int poss1(vi& atk,vi& def,vi& a){
    multiset<int> ms(all(a));
    for(auto& ele: def){
        auto it = ms.upper_bound(ele);
        if(it==ms.end())
            return 0;
        ms.erase(ms.find(*it));
    }
    int ans = 0;
    for(auto& ele: atk){
        auto it = ms.lower_bound(ele);
        if(it==ms.end())
            return 0;
        ans += (*it - ele);
        ms.erase(ms.find(*it));
    }
    for(auto& it: ms)
        ans += it;
    return ans;
}
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    vi atk, def;
    fr(i,n){
        string s;
        cin >> s;
        int x;
        cin >> x;
        if(s[0]=='A')
            atk.pb(x);
        else
            def.pb(x);
    }
    sort(all(atk));
    sort(all(def));
    vi a(m);
    fr(i, m) cin >> a[i];
    sort(all(a));
    vi pref(m, 0);
    fr(i,m){
        pref[i] = a[i];
        if(i)
            pref[i] += pref[i - 1];
    }
    auto get = [&](int l, int r) -> int {
        int ans = pref[r];
        if(l)
            ans -= pref[l - 1];
        return ans;
    };
    int curr = poss1(atk, def, a);
    int sum = 0, cnt = 0;
    for(auto& it: atk){
        sum += it;
        cnt++;
        int l = max(m - cnt, 0LL);
        if(a[l]<it)
            break;
        curr = max(curr, get(l,m-1)-sum);
    }
    print(curr);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}