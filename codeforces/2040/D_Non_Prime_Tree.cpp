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

namespace nt {

    using ll = long long;

    // --------------------------------------------------
    // Miller–Rabin for 64-bit integers
    // --------------------------------------------------
    ll modmul(ll a, ll b, ll m=MOD){
        __int128 r = (__int128)a * b;
        return (ll)(r % m);
    }

    ll power(ll a, ll d, ll m=MOD){
        ll r = 1;
        while(d){
            if(d & 1) r = modmul(r, a, m);
            a = modmul(a, a, m);
            d >>= 1;
        }
        return r;
    }

    bool isprime(ll n){
        if(n < 2) return false;
        for(ll p : {2,3,5,7,11,13,17,19,23,29,31,37})
            if(n == p) return true;
            else if(n % p == 0) return false;

        ll d = n - 1, s = 0;
        while((d & 1) == 0) d >>= 1, s++;

        for(ll a : {2,325,9375,28178,450775,9780504,1795265022}){
            if(a % n == 0) continue;
            ll x = power(a, d, n);
            if(x == 1 || x == n-1) continue;
            bool composite = true;
            for(int r = 1; r < s; r++){
                x = modmul(x, x, n);
                if(x == n-1){
                    composite = false;
                    break;
                }
            }
            if(composite) return false;
        }
        return true;
    }
} // namespace nt
using namespace nt;
int n;
const int N = 4e5;
vector<vi> adj;
vi ans,AntiSieve;
vi vis;

void dfs(int node=0, int par = -1){
    vi poss;
    int lim = sz(adj[node]) - (par!=-1);
    for (auto &off : AntiSieve){
        if(sz(poss)>=lim) break;
        int down = ans[node] - off, up = ans[node] + off;
        if(down>0 and !vis[down]){
            vis[down] = 1;
            poss.pb(down);
        }
        if(sz(poss)>=lim) break;
        if(up<=2*n and !vis[up]){
            vis[up] = 1;
            poss.pb(up);
        }
    }
    for(auto& nei: adj[node]){
        if(nei==par)
            continue;
        ans[nei] = poss.back();
        poss.pop_back();
    }
    for(auto& nei: adj[node]){
        if(nei==par)
            continue;
        dfs(nei,node);
    }
}

// Main Function
void solve() {
    cin >> n;
    adj.assign(n, {});
    ans.assign(n, 0);
    vis.assign(2*n+1, 0);
    fr(i,n-1){
        int u,v;
        cin >> u >> v;
        --u, --v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    ans[0] = 1;
    vis[1] = 1;
    dfs();
    fr(i, n) cout << ans[i] << " \n"[i == n - 1];
}

signed main() {
    OmPatel();
    int _ = 1;
    AntiSieve.pb(1);
    for (int i = 4; i <=4e5;++i){
        if(!isprime(i))
            AntiSieve.pb(i);
    }
        cin >> _;
    while (_-- > 0) solve();
    return 0;
}