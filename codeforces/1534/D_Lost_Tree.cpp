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
vi ask(int node){
    cout<<"? "<<node+1<<endl;
    vi ans(n);
    fr(i,n) cin>>ans[i];
    return ans;
}
// Main Function
void solve() {
    cin>>n;
    vi arr = ask(0);
    vector<pii> edges;
    vi odd,even;
    for(int i=0;i<n;++i){
        if(arr[i]&1) odd.pb(i);
        else if(arr[i]) even.pb(i);
        if(arr[i]==1) edges.pb({min(0LL,i),max(0LL,i)});
    }
    if(sz(odd)<sz(even)+1) swap(even,odd);
    for(auto& it: even){
        vi arr = ask(it);
        fr(i,n){
            if(arr[i]==1) edges.pb({min(it,i),max(it,i)});
        }
    }
    sort(all(edges));
    edges.erase(unique(all(edges)),end(edges));
    cout<<"!"<<endl;
    for(auto& [x,y]: edges) cout<<x+1<<" "<<y+1<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}