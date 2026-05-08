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
struct Fenwick{
    int n;
    vector<int> bit;
    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void add(int i, int val){
        for(; i <= n; i += i & -i) bit[i] += val;
    }

    int get(int i){
        int s = 0;
        for(; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    
    int get_val(int i) {
        return get(i) - get(i - 1);
    }
};

void solve() {
    int n, q;
    cin >> n >> q;
    Fenwick ft(n + 5);
    for(int i = 1; i <= n; i++) ft.add(i, 1);
    
    int l = 1, r = n;
    bool rev = false;

    while(q--){
        int t; cin >> t;
        if(t == 1){
            int p; cin >> p;
            int len = r - l + 1;
            if(!rev){
                if(2 * p <= len){
                    for(int i = 1; i <= p; i++) 
                        ft.add(l + 2 * p - i, ft.get_val(l + i - 1));
                    l += p;
                } else {
                    for(int i = p + 1; i <= len; i++) 
                        ft.add(l + 2 * p - i, ft.get_val(l + i - 1));
                    r = l + p - 1;
                    rev = true;
                }
            } else {
                if(2 * p <= len){
                    for(int i = 1; i <= p; i++) 
                        ft.add(r - 2 * p + i, ft.get_val(r - i + 1));
                    r -= p;
                } else {
                    for(int i = p + 1; i <= len; i++) 
                        ft.add(r - 2 * p + i, ft.get_val(r - i + 1));
                    l = r - p + 1;
                    rev = false;
                }
            }
        } else {
            int x, y; cin >> x >> y;
            if(!rev)
                cout << ft.get(l + y - 1) - ft.get(l + x - 1) << endl;
            else
                cout << ft.get(r - x) - ft.get(r - y) << endl;
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}