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
// Main Function
void solve() {
    int n,k; cin>>n>>k;
    if(n==k){
        cout<<0<<endl;
        return ;
    }
    if(k>n) print(-1);
    queue<pii> q;
    set<int> vis;
    q.push({n,0});
    vis.insert(n);
    int ans = -1;
    while(!q.empty()){
        auto [curr,sec] = q.front(); q.pop();
        if(curr==k) print(sec);
        if(curr<k) continue;
        int l = curr/2;
        int r = curr-l;
        if(!vis.count(l)){
            vis.insert(l);
            q.push({l,1+sec});
        }
        if(!vis.count(r)){
            vis.insert(r);
            q.push({r,1+sec});
        }
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}