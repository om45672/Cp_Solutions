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
inline int x(int num){
    return num + 9;
}
inline int y(int num){
    return num + 39;
}
inline int z(int num){
    if(num==32)
        return 2;
    return num + 69;
}
// Main Function
void solve() {
    int k;
    cin >> k;
    int adj[101][101];
    memset(adj, 0, sizeof adj);
    /*
        x1-x30 => 10-39
        y1-y30 => 40-69
        z1-z31 => 70-100
        z32 => 2
    */
    auto connect = [&](int a, int b) -> void{
        adj[a][b] = adj[b][a] = 1;
    };
    connect(1, x(1)), connect(1, y(1));
    for (int i = 1; i < 30;++i){
        connect(x(i), x(i + 1));
        connect(y(i), y(i + 1));
        connect(x(i), y(i + 1));
        connect(y(i), x(i + 1));
    }
    for (int i = 3; i <= 32;++i)
        connect(z(i), z(i - 1));
    fr(i,30){
        if(k&(1<<i)){
            connect(x(i + 1), z(i + 2));
        }
    }
    cout << 100 << endl;
    rep(i,1,100){
        rep(j,1,100){
            if(adj[i][j])
                cout << 'Y';
            else
                cout << 'N';
        }
        cout << endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}