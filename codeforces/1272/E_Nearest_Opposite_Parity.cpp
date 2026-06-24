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
int n;
// Main Function
void solve() {
    cin >> n;
    vi a(n);
    for(auto& it: a)
        cin >> it;

    vector<vi> rev(n);
    fr(i,n){
        int left = i - a[i];
        int right = i + a[i];
        if(left>=0)
            rev[left].pb(i);
        if(right<n)
            rev[right].pb(i);
    }
    auto bfs = [&](int parity){
        vi dist(n,INF);
        queue<int> q;
        fr(i,n){
            if((a[i]&1)==parity){
                dist[i] = 0;
                q.push(i);
            }
        }
        while(!q.empty()){
            auto u = q.front();
            q.pop();
            for(auto& v: rev[u]){
                if(dist[v]==INF){
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }
        return dist;
    };
    vi even = bfs(0);
    vi odd = bfs(1);
    fr(i,n){
        int res;
        if(a[i]&1)
            res = even[i];
        else res = odd[i];
        cout << (res == INF ? -1 : res) << " \n"[i == n - 1];
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}