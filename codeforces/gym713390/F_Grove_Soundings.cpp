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
    int n; cin>>n;
    cout<<"? ";
    rep(i,1,n) cout<<1<<" "; cout<<endl;
    vi deg(n+1,0);
    queue<int> q;
    rep(i,1,n){
        int x; cin>>x;
        deg[i] = x;
        if(x==1) q.push(i);
    }
    cout<<"? ";
    rep(i,1,n) cout<<i<<" "; cout<<endl;
    vi sum(n+1,0);
    rep(i,1,n){
        int x; cin>>x;
        sum[i] = x;
    }
    vector<pii> ans;
    while(!q.empty()){
        auto node =q.front(); q.pop();
        int nei = sum[node];
        if(nei==0) continue;
        ans.pb({min(node,nei),max(node,nei)});
        sum[nei]-=node;
        if(--deg[nei]==1) q.push(nei);
    }
    sort(all(ans)); ans.erase(unique(all(ans)),end(ans));
    cout<<"! "<<sz(ans)<<endl;
    for(auto& [x,y]: ans) cout<<x<<" "<<y<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}