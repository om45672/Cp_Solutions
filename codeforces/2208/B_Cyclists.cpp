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

// Main Function
void solve() {
    int n, k, p, m;
    cin >> n >> k >> p >> m;
    --p;
    vi a(n);
    fr(i, n) cin >> a[i];
    if(k==n){
        print(m / a[p]);
    }
    set<pair<int,int>> s;
    fr(i, k) s.insert({a[i],i});
    queue<int> q;
    for (int i = k ; i < n;++i)
        q.push(i);
    int cost = 0;
    int ans = 0;
    while(cost<=m){
        if(s.count({a[p],p}) and (cost+a[p])<=m){
            cost += a[p];
            ans++;
            s.erase({a[p],p});
            q.push(p);
            if(!q.empty()){
                s.insert({a[q.front()],q.front()});
                q.pop();
            }
        }
        else{
            auto [x,y] = *s.begin();
            cost += x;
            s.erase({x, y});
            q.push(y);
            if(!q.empty()){
                s.insert({a[q.front()],q.front()});
                q.pop();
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