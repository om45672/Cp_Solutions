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
int n,k;
vi a,b,sub,poss;
map<int,int> mpp;
vector<vi> adj;
void get(int node=1,int par=0){
    sub[node] = a[node-1];
    for(auto& it: adj[node]){
        if(it==par) continue;
        get(it,node);
        sub[node]^=sub[it];
    }
}
vi dfs(int node=1,int par=0){
    vi dp(sz(poss),0);
    dp[mpp[0]] = 1;
    for(auto& it: adj[node]){
        if(it==par) continue;
        vi cdp = dfs(it,node);
        vi ndp(sz(poss),0);
        fr(i,sz(poss)){
            if(!dp[i]) continue;
            fr(j,sz(poss)){
                if(!cdp[j]) continue;
                int take  = poss[i]^poss[j];
                if(mpp.count(take)){
                    int idx = mpp[take];
                    ndp[idx] = (ndp[idx]+((1LL*dp[i]*cdp[j]%MOD)))%MOD;
                }
                int cval = sub[it]^poss[j];
                bool found = 0;
                for(auto& itt: b){
                    if(itt==cval){
                        found = 1;
                        break;
                    }
                }
                if(found){
                    int cur = poss[i]^sub[it];
                    if(mpp.count(cur)){
                        int idx = mpp[cur];
                        ndp[idx] = (ndp[idx]+((1LL*dp[i]*cdp[j])%MOD))%MOD;
                    }
                }
            }
        }
        dp = ndp;
    }
    return dp;
}
// Main Function
void solve() {
    cin>>n>>k;
    adj.assign(n+1,{});
    fr(i,n-1){
        int u,v; cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    a.resize(n),b.resize(k);
    fr(i,n) cin>>a[i];
    fr(i,k) cin>>b[i];
    poss.clear();
    for(int i=0;i<(1<<k);++i){
        int val =0;
        for(int bit=0;bit<k;++bit){
            if((i>>bit)&1) val^=b[bit];
        }
        poss.pb(val);
    }
    sort(all(poss));
    poss.erase(unique(all(poss)),end(poss));
    mpp.clear();
    fr(i,sz(poss)) mpp[poss[i]] = i;
    sub.assign(n+1,0);
    get();
    vi dp = dfs();
    int ans = 0;
    fr(i,sz(poss)){
        if(!dp[i]) continue;
        int val = sub[1]^poss[i];
        for(auto& it: b){
            if(val==it){
                ans =(ans+dp[i])%MOD;
                break;
            }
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