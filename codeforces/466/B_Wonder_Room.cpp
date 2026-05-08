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
    int n, a, b;
    cin >> n >> a >> b;
    if(6*n<=a*b){
        cout << a * b << endl;
        cout << a << " " << b << endl;
        return;
    }
    bool f = 0;
    if(a>b){
        swap(a, b);
        f = 1;
    }
    int ar = LINF, a1, b1, tempb;
    for (int i = a; i * i <= 6 * n;++i){
        tempb = 6 * n / i;
        if(tempb*i<6*n)
            tempb++;
        if(tempb<b)
            continue;
        if(tempb*i<ar){
            ar = tempb * i;
            a1 = i;
            b1 = tempb;
        }
    }
    if(f)
        swap(a1, b1);
    cout << ar << endl;
    cout << a1 << " " << b1 << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}