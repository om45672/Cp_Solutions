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
int n;
vi a;
// Main Function
void solve() {
    cin>>n;
    a.resize(n+1);
    fr(i,n) cin>>a[i+1];
    /*
        if ai is the mex then at least one number in range for all number smaller then ai , s*x (s+1)*x-1
        and no number in the range ai*x (ai+1)*x-1

        so for each element we can find the forbidden range and then just union it at last?
    */
   vector<pii> forbidden;
    rep(i,1,n){
        int l = a[i]*i,r=min(n-1,((a[i]+1)*i)-1);
        if(l<=n-1) forbidden.pb({l,r});
    }
    sort(all(forbidden));
    int end = -1;
    set<int> st; rep(i,0,n-1) st.insert(i);
    for(auto& [l,r]: forbidden){
        l = max(l,end);
        rep(i,l,r) if(st.count(i)) st.erase(i);
        end = max(end,r);
    }
    vi vis(n,0);
    for(auto i: views::iota(0,n) | vf([&](int x){return st.count(x);})) vis[i] = 1;
    for(int i=1;i<n;++i) vis[i]+=vis[i-1];
    auto get = [&](int l,int r){
        l = max(0LL,l),r=min(n-1,r);
        return vis[r]-(l?vis[l-1]:0);
    };
    rep(x,1,n){
        for(int s=0;s<a[x];++s){
            int l = s*x,r=((s+1)*x)-1;
            if(l>=n) print(-1);
            if(!get(l,r)) print(-1);
        }
    }
    cout<<sz(st)<<endl;
    for(auto& it: st) cout<<it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}