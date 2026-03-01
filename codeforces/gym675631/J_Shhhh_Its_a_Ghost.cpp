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
#define yes cout << "Alice\n"
#define no cout << "Bob\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global

// Main Function
void solve() {
    int n;
    cin >> n;
    vi a(n);
    fr(i, n) cin >> a[i];
    vi p(n), deg(n);
    vector<vi> radj(n);
    fr(i,n){
        cin >> p[i];
        --p[i];
        deg[p[i]]++;
        radj[p[i]].pb(i);
    }
    queue<int> q;
    fr(i, n) if (!deg[i]) q.push(i);
    while(sz(q)){
        auto node = q.front();
        q.pop();
        if(!--deg[p[node]])
            q.push(p[node]);
    }
    vi dist(n,-1);
    while(sz(q))
        q.pop();
    fr(i, n) if (deg[i]) dist[i] = 0, q.push(i);
    while(!q.empty()){
        auto node = q.front();
        q.pop();
        for(auto& it: radj[node]){
            if(dist[it]==-1){
                dist[it] = 1 + dist[node];
                q.push(it);
            }
        }
    }
    int ans = 0;
    fr(i, n) if (dist[i] % 2 == 0) ans ^= a[i];
    ans == 0 ? no : yes;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}