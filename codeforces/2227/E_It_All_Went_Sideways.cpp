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
struct Fenwick {
    int n;
    vector<int> tree;
    Fenwick(int n) : n(n), tree(n + 1, 0) {}
    void add(int i, int delta) {
        for (; i <= n; i += i & -i) tree[i] += delta;
    }
    int query(int i) {
        int sum = 0;
        for (; i > 0; i -= i & -i) sum += tree[i];
        return sum;
    }
    int query(int l, int r) {
        if (l > r) return 0;
        return query(r) - query(l - 1);
    }
};

// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    vi maxi(n + 2, -1);
    fr(i, n){
        cin >> a[i];
        maxi[a[i]] = i;
    }
    vi right(n + 2, -1);
    rep(i, 2, n + 1) right[i] = max(right[i - 1], maxi[i - 1]);
    struct OFF{
        int h, t, idx;
    };
    vector<vector<OFF>> query(n);
    rep(i,1,n){
        if(right[i]>=0){
            query[right[i]].pb({i, 1, i});
        }
    }
    fr(i,n){
        query[i].pb({a[i], 2, i});
    }
    Fenwick ft(n + 1);
    vi org(n + 1, 0),chg(n,0);
    fr(i,n){
        for(auto& it: query[i]){
            if(it.t==1)
                org[it.idx] = ft.query(it.h, n);
            else if(it.t==2)
                chg[it.idx] = ft.query(it.h, n);
        }
        ft.add(a[i], 1);
    }
    int ans = 0;
    rep(i, 1, n) ans += org[i];
    int curr = ans;
    fr(i,n){
        if(i>=right[a[i]]){
            curr = max(curr,ans - org[a[i]] + chg[i]);
        }
    }
    print(curr);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}