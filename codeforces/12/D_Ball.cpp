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
struct Lady{
    int b,i,r;
};
// Main Function
void solve() {
    int n; cin>>n;
    vector<Lady> a(n);
    fr(i,n) cin>>a[i].b;
    fr(i,n) cin>>a[i].i;
    fr(i,n) cin>>a[i].r;
    sort(all(a),[&](const auto& x,const auto& y){
        return x.b>y.b;
    });
    vi comp;
    for(auto& it: a) comp.pb(it.i);
    sort(all(comp));
    comp.erase(unique(all(comp)),end(comp));
    int m = sz(comp);
    vi bit(m+1,-1);
    auto update = [&](int i,int val){
        for(;i<=m;i+=i&-i) bit[i] = max(bit[i],val);
    };
    auto query = [&](int i){
        int res = -1;
        for(;i>0;i-=i&-i) res =max(res,bit[i]);
        return res;
    };
    int ans =0;
    for(int i=0;i<n;){
        int j = i;
        while(j<n and a[j].b==a[i].b) j++;
        rep(k,i,j-1){
            int I = a[k].i;
            int R = a[k].r;
            int pos = upper_bound(all(comp),I)-begin(comp)+1;
            if(pos<=m){
                int rev = m-pos+1;
                if(query(rev)>R)
                ans++;
            }
        }
        rep(k,i,j-1){
            int pos = lower_bound(all(comp),a[k].i)-begin(comp)+1;
            int rev = m-pos+1;
            update(rev,a[k].r);
        }
        i=j;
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