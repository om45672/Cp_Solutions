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
/*
    which line to optimize ??
    du+(u-v)^2  = u*u + v*v -2*u*v+du
    m = -2u   y-intercept = u*u+du
*/
struct CHT {
    struct Line {
        int slope, yIntercept;

        Line(int slope, int yIntercept) : slope(slope), yIntercept(yIntercept) {}

        int val(int x) {
            return slope * x + yIntercept;
        }

        int intersect(Line y) {
            return (y.yIntercept - yIntercept + slope - y.slope - 1) / (slope - y.slope);
        }
    };

    deque<pair<Line, int>> dq;

    void insert(int slope, int yIntercept) {
        Line newLine(slope, yIntercept);

        while (dq.size() > 1 && dq.back().second >= dq.back().first.intersect(newLine))
            dq.pop_back();

        if (dq.empty()) {
            dq.emplace_back(newLine, 0);
            return;
        }

        dq.emplace_back(newLine, dq.back().first.intersect(newLine));
    }

    int query(int x) {
        while (dq.size() > 1) {
            if (dq[1].second <= x) dq.pop_front();
            else break;
        }
        return dq[0].first.val(x);
    }

    int query2(int x) {
        auto qry = *lower_bound(dq.rbegin(), dq.rend(),
                                make_pair(Line(0, 0), x),
                                [&](const pair<Line, int> &a, const pair<Line, int> &b) {
                                    return a.second > b.second;
                                });

        return qry.first.val(x);
    }
};
// Main Function
void solve() {
    int n,m,k; cin>>n>>m>>k;
    vector<vector<pii>> adj(n+1);
    fr(i,m){
        int u,v; cin>>u>>v;
        int w; cin>>w;
        adj[u].pb({v,w});
        adj[v].pb({u,w});
    }
    auto dijkstra = [&](vi& dist){
        priority_queue<pii,vector<pii>,greater<>> pq;
        rep(i,1,n) if(dist[i]!=LINF) pq.push({dist[i],i});
        while(!pq.empty()){
            auto [d,node] = pq.top(); pq.pop();
            if(dist[node]<d) continue;
            for(auto& [nei,wt]: adj[node]){
                int ndist = d+wt;
                if(dist[nei]>ndist){
                    dist[nei] = ndist;
                    pq.push({ndist,nei});
                }
            }
        }
        return void();
    };
    vi dp(n+1,LINF),ndp(n+1,LINF);
    dp[1] = 0;
    dijkstra(dp);
    fr(i,k){
        CHT cht;
        rep(u,1,n){
            if(dp[u]==LINF) continue;
            cht.insert(-2*u,dp[u]+u*u);
        }
        rep(v,1,n) ndp[v] = v*v+cht.query(v);
        dp.swap(ndp);
        dijkstra(dp);
    }
    rep(i,1,n) cout<<dp[i]<<" \n"[i==n];
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}