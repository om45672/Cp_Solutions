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
struct Fenwick{
    int n; 
    vi bit;
    Fenwick(int n){
        this->n = n+6;
        bit.assign(n+6,0);
    }
    void add(int i,int v){
        for(;i<=n;i+=i&-i) bit[i]+=v;
    }
    int get(int i){
        int s = 0;
        for(;i>0;i-=i&-i) s+=bit[i];
        return s; 
    }
};
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    fr(i,n) cin>>a[i];
    Fenwick left(n),right(n);
    auto temp = a;
    sort(all(temp));
    temp.erase(unique(all(temp)),end(temp));
    for(auto& it: a){
        it = lower_bound(all(temp),it)-begin(temp)+2;
    }
    fr(i,n) right.add(a[i],1);
    int ans = 0;
    fr(i,n){
        right.add(a[i],-1);
        int l = left.get(n+5)-left.get(a[i]);
        int r = right.get(a[i]-1);
        left.add(a[i],1);
        ans+=l*r;
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}