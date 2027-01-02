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

// Main Function
void solve() {
    int n,m,x,k,y;
    cin>>n>>m>>x>>k>>y;
    vi a(n),b(m);
    a.resize(n);
    b.resize(m);
    for(auto& it: a) cin>>it;
    for(auto& it: b) cin>>it;
    int ans = 0;
    int l=-1,j=0;
    auto get = [&](int left,int right)->bool{
        int len = right-left-1;
        if(len<=0) return true;
        int mx = 0;
        rep(idx,left+1,right-1) mx = max(mx,a[idx]);
        int border = 0;
        if(left>=0) border = max(border,a[left]);
        if(right<n) border = max(border,a[right]);
        if(len<k){
            if(mx<border) ans+=len*y;
            else return false;
        } else {
            if(x<k*y) ans+=(len/k)*x+(len%k)*y;
            else {
                if(mx<border) ans+=len*y;
                else ans+=x+(len-k)*y;
            }
        }
        return true;
    };
    fr(i,n){
        if(j<m and a[i]==b[j]){
            if(!get(l,i)) print(-1);
            l = i;
            ++j;
        }
    }
    if(j<m or !get(l,n)) print(-1);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}
