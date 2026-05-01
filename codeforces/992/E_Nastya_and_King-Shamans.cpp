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
int N;
int a[(int)2e5 + 5];
struct Fenwick{
    int n;
    vi bit;
    Fenwick(int n){
        this->n = n;
        bit.assign(n + 1, 0);
    }
    void add(int i,int val){
        for (; i <= n;i+=i&-i)
            bit[i] += val;
    }
    int get(int i){
        int s = 0;
        for (; i > 0;i-=i&-i)
            s += bit[i];
        return s;
    }
    int Kth(int k){
        int sum = 0, pos = 0;
        for (int i = __lg(n); i >= 0;--i){
            int pw = (1 << i);
            if(pos+pw<=n and sum+bit[pos+pw]<k){
                sum += bit[pos + pw];
                pos += pw;
            }
        }
        return 1 + pos;
    }
    int query(){
        int sum = 0;
        while(1){
            int idx = Kth(2 * sum);
            if(idx>N)
                return -1;
            sum = get(idx);
            if(2*a[idx]==sum)
                return idx;
        }
    }
};
// Main Function
void solve() {
    int n,q;
    cin >> n >> q;
    N = n;
    Fenwick ft(n+10);
    rep(i, 1, n) cin >> a[i],ft.add(i,a[i]);
    while(q--){
        int p, x;
        cin >> p >> x;
        int delta = x-a[p];
        ft.add(p, delta);
        a[p] = x;
        cout << ft.query() << endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}