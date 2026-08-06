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

// Main Function
void solve() {
    int n; cin>>n;
    vi b(n);
    map<int,int> mpp;
    map<int,vi> idx;
    for(auto& it: b) cin>>it,mpp[it]++;
    fr(i,n) idx[b[i]].pb(i);
    auto temp = b;
    sort(all(temp));
    temp.erase(unique(all(temp)),end(temp));
    if(temp[0]!=0) print(-1);
    if(sz(temp)==1){
        fr(i,n) cout<<1<<" \n"[i==n-1];
        return ;
    }
    vi a;
    for(int i=1;i<sz(temp);++i){
        if((temp[i]-temp[i-1])%mpp[temp[i-1]]!=0) print(-1);
        a.pb((temp[i]-temp[i-1])/mpp[temp[i-1]]);
    }
    a.pb(a.back()+1);
    for(int i=1;i<sz(a);++i) if(a[i-1]>=a[i]) print(-1);
    vi ans(n);
    fr(i,sz(temp)){
        auto& vec = idx[temp[i]];
        for(auto& id: vec) ans[id] = a[i];
    }
    for(auto& it: ans) cout<<it<<" ";
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}