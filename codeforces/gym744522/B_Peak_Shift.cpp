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
#define vf views::filter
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
struct Fenwick{
    int n;
    vector<int> bit;

    Fenwick(int n){
        this->n = n;
        bit.assign(n + 1, 0);
    }

    void add(int i, int val){
        for(; i <= n; i += i & -i)
            bit[i] += val;
    }

    int get(int i){
        int s = 0;
        for(; i > 0; i -= i & -i)
            s += bit[i];
        return s;
    }

    int Kth(int k){
        int pos = 0, sum = 0;
        for(int i = __lg(n); i >= 0; --i){
            int pw = (1 << i);
            if(pos + pw <= n && sum + bit[pos + pw] < k){
                pos += pw;
                sum += bit[pos];
            }
        }
        return 1 + pos;
    }
};
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n); fr(i,n) cin>>a[i];
    Fenwick ft(n);
    int gc = 0;
    for(int i=n-1;i>=0;--i){
        gc = gcd(ft.get(a[i]),gc);
        ft.add(a[i],1);
        
    }
    int ans = 0;
    if(gc==0) print(n-1);
    for(int i=1;i*i<=gc;++i){
        if(gc%i==0){
            ++ans;
            int sec = gc/i;
            if(sec!=i) ++ans;
        }
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}
