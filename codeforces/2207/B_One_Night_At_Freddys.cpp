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
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i, n) for (int i = 0; i < (n); ++i)
#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)

// Global

// Main Function
void solve(){
    int n, m, l;
    cin >> n >> m >> l;
    set<int> st;
    fr(i, n){
        int x;
        cin >> x;
        st.insert(x);
    }
    multiset<int> ms;
    for (int i = 0; i <m; ++i)
        ms.insert(0);
    rep(i, 1, l){
        while(sz(ms)>(sz(st)+1)){
            ms.erase(ms.find(*ms.begin()));
        }
        int mini = *ms.begin();
        ms.erase(ms.find(mini));
        mini++;
        ms.insert(mini);
        if (st.count(i)){
            st.erase(i);
            int maxi = *ms.rbegin();
            ms.erase(ms.find(maxi));
            ms.insert(0);
        }
        if (st.empty()){
            int maxi = *ms.rbegin();
            ms.erase(ms.find(maxi));
            maxi += (l - i);
            ms.insert(maxi);
            break;
        }
    }
    cout << *ms.rbegin() << endl;
}

signed main(){
    ios_base::sync_with_stdio(0);
    int _ = 1;
    cin >> _;
    while (_-- > 0)
        solve();
    return 0;
}