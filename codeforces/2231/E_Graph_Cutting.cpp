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
    int n, d;
    cin >> n >> d;
    vector<vi> adj(n + 1);
    fr(i,n-1){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    int ans = 0;
    auto dfs = [&](this auto&& dfs,int node=1,int par=0)->pair<vi,vi>{
        vi dp1,dp2;
        dp1.pb(1);
        dp2.pb(0);
        for(auto& nei: adj[node]){
            if(nei==par)
                continue;
            auto [neidp1, neidp2] = dfs(nei, node);
            vi ndp1(min(sz(neidp1) + 1, d));
            for (int i = 0; i < sz(neidp1) and i + 1 < sz(ndp1);++i){
                ndp1[i + 1] = neidp1[i];
            }
            vi ndp2(min(sz(neidp2) + 1, d));
            for (int i = 0; i < sz(neidp2) and i + 1 < sz(ndp2);++i){
                ndp2[i + 1] = neidp2[i];
            }
            int l1 = sz(dp1), l2 = sz(dp2);
            int nl1 = sz(ndp1), nl2 = sz(ndp2);
            fr(i,l2){
                int j = d - i - 1;
                if(j>=0 and j<nl1)
                    ans += dp2[i] * ndp1[j];
            }
            fr(i,l1){
                int j = d - i - 1;
                if(j>=0 and j<nl2)
                    ans += dp1[i] * ndp2[j];
            }
            int maxi = min(d - 1, l1 + nl1 - 2);
            if(sz(dp2)<=maxi)
                dp2.resize(maxi + 1, 0);
            fr(i,l1){
                if(!dp1[i])
                    continue;
                for (int j = 0; j < nl1;++j){
                    if(i+j<=maxi){
                        dp2[i + j] += dp1[i] * ndp1[j];
                    }
                }
            }
            if(sz(dp1)<nl1)
                dp1.resize(nl1, 0);
            fr(i, nl1) dp1[i] += ndp1[i];
            if(sz(dp2)<nl2)
                dp2.resize(nl2, 0);
            fr(i, nl2) dp2[i] += ndp2[i];
        }
        return {dp1,dp2};
    };
    dfs();
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}