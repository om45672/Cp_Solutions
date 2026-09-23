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
const int N = 200000;
int a[N],b[N],d[N];
vi line[N];

void dfs(int t=0,int f=-1){
    vi::iterator it;
    int s = 0;
    d[t] = b[t];
    for(it=line[t].begin();it!=line[t].end();++it){
        if(*it==f) continue;
        dfs(*it,t);
        s+=a[*it];
        if(b[*it]!=d[*it]) d[t]=gcd(d[t],d[*it]);
    }
    d[t] = gcd(d[t],s);
}

// Main Function
void solve() {
    int n; cin>>n;
    fr(i,n) cin>>a[i];
    fr(i,n) cin>>b[i];
    fr(i,n-1){
        int u,v; cin>>u>>v; --u,--v;
        line[u].pb(v);
        line[v].pb(u);
    }
    dfs();
    int ans = 0;
    fr(i,n) ans+=b[i]-(d[i]-a[i]%d[i]);
    cout<<ans<<endl;
    fr(i,n) line[i].clear();
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}