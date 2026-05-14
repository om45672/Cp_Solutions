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
int n, s1, s2, m1, m2;
vector<vi> a, b;
vi good;
// Main Function
void solve() {
    cin >> n >> s1 >> s2 >> m1;
    a.assign(n, {});
    fr(i,m1){
        int u, v;
        cin >> u >> v;
        --u, --v;
        a[u].pb(v);
        a[v].pb(u);
    }
    for(auto& it: a)
        sort(all(it));
    cin >> m2;
    b.assign(n, {});
    fr(i,m2){
        int u, v;
        cin >> u >> v;
        --u, --v;
        b[u].pb(v);
        b[v].pb(u);
    }
    for(auto& it: b)
        sort(all(it));
    good.assign(n, 0);
    fr(node,n){
        int i = 0, j = 0;
        while(i<sz(a[node]) and j<sz(b[node])){
            if(a[node][i]==b[node][j]){
                good[node] = 1;
                break;
            } else if(a[node][i]>b[node][j])
                j++;
            else
                i++;
        }
    }
    vector<vi> dist(n, vi(n, LINF));
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<>> pq;
    --s1, --s2;
    dist[s1][s2] = 0;
    pq.push({0, s1, s2});
    while(!pq.empty()){
        auto [d, u, v] = pq.top();
        pq.pop();
        if(d!=dist[u][v])
            continue;
        for(auto& nu: a[u]){
            for(auto& nv: b[v]){
                int nd = d + abs(nu - nv);
                if(nd<dist[nu][nv]){
                    dist[nu][nv] = nd;
                    pq.push({nd, nu, nv});
                }
            }
        }
    }
    int ans = LINF;
    fr(i, n) if (good[i]) ans = min(ans, dist[i][i]);
    if(ans==LINF)
        print(-1);
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}