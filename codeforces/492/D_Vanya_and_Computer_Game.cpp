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
int n, x, y;
vi a;
// Main Function
void solve() {
    cin >> n >> x >> y;
    a.resize(n);
    fr(i, n) cin >> a[i];
    struct Frac{
        int num, den;
        bool flag;
    };
    vector<Frac> arr;
    map<pii, int> mpp;
    rep(i, 1, y) arr.pb({i/gcd(i,y), y/gcd(i,y),1}),mpp[{i/gcd(i,y), y/gcd(i,y)}]++;
    rep(i, 1, x) arr.pb({i/gcd(i,x), x/gcd(i,x),0}),mpp[{i/gcd(i,x), x/gcd(i,x)}]++;
    sort(all(arr), [&](const auto &p, const auto &q)
         { return p.num * q.den < p.den * q.num; });
    fr(i,n){
        a[i] %= (x + y);
        if(a[i]==0){
            cout << "Both" << endl;
            continue;
        }
        a[i]--;
        if(mpp[{arr[a[i]].num,arr[a[i]].den}]>1){
            cout << "Both" << endl;
            continue;
        }
        cout << (arr[a[i]].flag ? "Vova" : "Vanya") << endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}