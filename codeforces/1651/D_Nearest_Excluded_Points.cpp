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
#define mp make_pair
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
    vi x(n),y(n);
    set<pii> s;
    map<pii,int> id;
    for(int i=0;i<n;++i){
        cin>>x[i]>>y[i];
        id[mp(x[i],y[i])] = i;
    }
    for(int i=0;i<n;++i){
        s.emplace(x[i]-1,y[i]);
        s.emplace(x[i]+1,y[i]);
        s.emplace(x[i],y[i]-1);
        s.emplace(x[i],y[i]+1);
    }
    vector<pii> ans(n,mp(-1,-1));
    queue<array<int,4>> q;
    for(auto& [x,y]: s){
        if(!id.count(mp(x,y))) q.push({x,y,x,y});
    }
    while(!q.empty()){
        auto [x,y,fx,fy] = q.front();
        q.pop();
        for(auto& [nx,ny]:{pair(x-1,y),{x+1,y},{x,y-1},{x,y+1}}){
            if(!id.count(pair(nx,ny))) continue;
            ans[id[pair(nx,ny)]] = pair(fx,fy);
            id.erase(pair(nx,ny));
            q.push({nx,ny,fx,fy});
        }
    }
    for(auto& [x,y]: ans) cout<<x<<" "<<y<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}