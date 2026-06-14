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
#define print(x) do{ cout<<"! " << x <<endl; return; } while(0)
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
int n,p; 
int ask(int l,int r){
    cout << "? " << l << " " << r << endl;
    int x;
    cin >> x;
    return x;
}
int get(int l,int r){
    if(l==r)
        return l;
    if(r<p){
        int mid = (l + r + 1) >> 1;
        if(ask(mid,p)==p)
            return get(mid, r);
        else
            return get(l, mid - 1);
    } else{
        int mid = (l + r) >> 1;
        if(ask(p,mid)==p)
            return get(l, mid);
        else
            return get(mid + 1, r);
    }
}
// Main Function
void solve() {
    cin >> n;
    p = ask(1, n);
    int ans = -1;
    if(p==1)
        ans = get(2, n);
    else if(p==n)
        ans = get(1, n - 1);
    else{
        if(ask(1,p)==p)
            ans = get(1, p - 1);
        else
            ans = get(p + 1, n);
    }
    cout << "! " << ans << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}