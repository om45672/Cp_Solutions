#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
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
const int N = 2e5 + 5;
int n;
vi a;
int spf[N];
void init(){
    rep(i, 1, N - 1) spf[i] = i;
    for (int i = 2; i * i < N;++i){
        if(spf[i]==i){
            for (int j = i * i; j < N;j+=i){
                if(spf[j]==j)
                    spf[j] = i;
            }
        }
    }
}
vi prime(int x){
    vi res;
    while(x>1){
        int p = spf[x];
        res.pb(p);
        while(x%p==0)
            x /= p;
    }
    return res;
}
vi vis,dist;
vector<vi> adj;
int get(vector<pii>& edg){
    adj.assign(n, {});
    for(auto& [x,y]: edg){
        adj[x].pb(y);
        adj[y].pb(x);
    }
    vis.assign(n, 0);
    int best = 0;
    fr(i,n){
        if(adj[i].empty() or vis[i])
            continue;
        queue<int> q;
        q.push(i);
        vis[i] = 1;
        vi comp;
        comp.pb(i);
        while(!q.empty()){
            auto node = q.front();
            q.pop();
            for(auto& it: adj[node]){
                if(!vis[it]){
                    vis[it] = 1;
                    q.push(it);
                    comp.pb(it);
                }
            }
        }
        auto bfs = [&](int src) {
            queue<int> q;
            dist.assign(n, -1);
            q.push(src);
            dist[src] = 0;
            int maxi = src;
            while(!q.empty()){
                auto node = q.front();
                q.pop();
                maxi = node;
                for(auto& it: adj[node]){
                    if(dist[it]==-1){
                        dist[it] = 1 + dist[node];
                        q.push(it);
                    }
                }
            }
            return pair(maxi, dist[maxi]);
        };
        auto [a, _] = bfs(i);
        auto [b, dia] = bfs(a);
        best = max(best, dia + 1);
    }
    return best;
}

// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    int ans = 0;
    fr(i, n){
        cin >> a[i];
        if(a[i]>1)
            ans = 1;
    };
    unordered_map<int, vector<pii>> mpp;
    fr(i,n-1){
        int u, v;
        cin >> u >> v;
        --u, --v;
        int gc = gcd(a[u], a[v]);
        if(gc==1)
            continue;
        auto primes = prime(gc);
        for(auto& it: primes){
            mpp[it].pb({u, v});
        }
    }
    for(auto& [_,edg]: mpp)
        ans = max(ans, get(edg));
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    init();
    while (_-- > 0) solve();
    return 0;
}