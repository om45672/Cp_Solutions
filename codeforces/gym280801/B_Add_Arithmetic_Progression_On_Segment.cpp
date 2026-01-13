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
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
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
struct FenwickTree {
    vector<int> bit;
    int n;
    FenwickTree(int n) {
        this->n = n;
        bit.assign(n+1, 0);
    }
    int sum(int r) {
        int ret = 0;
        for (; r >0;r-=r&-r) ret += bit[r];
        return ret;
    }
    void add(int idx, int delta) {
        for (;idx <=n;idx+=idx&-idx) bit[idx] += delta;
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    FenwickTree ftb(n),ftd(n);
    fr(i,m){
        int t; cin>>t;
        if(t&1){
            int l,r,a,d; cin>>l>>r>>a>>d;
            int B = a-d*l;
            ftb.add(l,B),ftd.add(l,d);
            if(r+1<=n) ftb.add(r+1,-B),ftd.add(r+1,-d);
        }
        else{
            int i; cin>>i;
            cout<<ftb.sum(i)+ftd.sum(i)*i<<endl;
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}