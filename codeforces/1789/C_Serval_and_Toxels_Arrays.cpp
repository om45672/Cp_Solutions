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
    int n,m; cin>>n>>m;
    vi a(n);
    fr(i,n) cin>>a[i];
    map<int,int> pos,freq;
    for(auto& it: a) pos[it] = 0; 
    rep(i,1,m){
        int p,v; cin>>p>>v; 
        --p;
        int prev = a[p];
        if(prev==v) continue;
        freq[prev]+=i-pos[prev];
        pos.erase(prev);
        if(pos.count(v)){
            freq[v]+=i-pos[v];
            pos.erase(v);
        }
        a[p] = v;
        pos[v] = i;
    }
    for(auto& [val,p]: pos) freq[val]+=m+1-p;
    int dup = 0;
    for(auto& [val,f]: freq) dup+=f*(f-1)/2;
    int ans = n*m*(m+1);
    cout<<ans-dup<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}